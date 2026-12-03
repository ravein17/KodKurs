/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Реализация модуля сетевого взаимодействия и аутентификации.
 */
#include "communicator.h"
#include "errors.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <cryptopp/hex.h>
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>
#include <memory>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace CPP = CryptoPP; ///< Сокращенное имя пространства имен библиотеки Crypto++

Communicator::Communicator(const std::string& address,
                           uint16_t port,
                           const std::string& login,
                           const std::string& password)
    : address(address), port(port), login(login), password(password)
{
}

Communicator::~Communicator()
{
    disconnect();
}

std::string Communicator::generateSalt()
{
    constexpr int salt_size = 8;
    CPP::byte salt[salt_size];
    CPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(salt, salt_size);

    std::string salt_16;
    CPP::ArraySource(salt, salt_size, true,
                     new CPP::HexEncoder(
                         new CPP::StringSink(salt_16)));
    return salt_16;
}

std::string Communicator::computeHash(const std::string& salt_16, const std::string& pass)
{
    CPP::SHA256 sha256;
    std::string hash_16;
    CPP::StringSource(
        std::string(salt_16).append(pass),
        true,
        new CPP::HashFilter(
            sha256,
            new CPP::HexEncoder(
                new CPP::StringSink(hash_16))));
    return hash_16;
}

void Communicator::sendAll(const void* buf, size_t len)
{
    const char* ptr = static_cast<const char*>(buf);
    size_t sent = 0;
    while (sent < len) {
        ssize_t rc = send(s, ptr + sent, len - sent, 0);
        if (rc <= 0) {
            throw NetworkError(__func__,
                               "bytes_sent=" + std::to_string(sent) + ", total=" + std::to_string(len),
                               std::string("Ошибка отправки данных: ") + std::strerror(errno));
        }
        sent += static_cast<size_t>(rc);
    }
}

void Communicator::recvAll(void* buf, size_t len)
{
    char* ptr = static_cast<char*>(buf);
    size_t received = 0;
    while (received < len) {
        ssize_t rc = recv(s, ptr + received, len - received, 0);
        if (rc < 0) {
            throw NetworkError(__func__,
                               "bytes_received=" + std::to_string(received) +
                                   ", expected=" + std::to_string(len),
                               std::string("Ошибка приема данных: ") + std::strerror(errno));
        }
        if (rc == 0) {
            throw NetworkError(__func__,
                               "bytes_received=" + std::to_string(received) +
                                   ", expected=" + std::to_string(len),
                               "Сервер преждевременно разорвал соединение");
        }
        received += static_cast<size_t>(rc);
    }
}

void Communicator::connect()
{
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        throw NetworkError(__func__, "address=" + address + ", port=" + std::to_string(port),
                           std::string("Ошибка создания сокета: ") + std::strerror(errno));
    }

    struct timeval timeout {180, 0};
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    std::unique_ptr<sockaddr_in> self_addr(new sockaddr_in{});
    self_addr->sin_family = AF_INET;
    self_addr->sin_port = 0;
    self_addr->sin_addr.s_addr = 0;

    int rc = bind(s, reinterpret_cast<const sockaddr*>(self_addr.get()), sizeof(sockaddr_in));
    if (rc == -1) {
        int err = errno;
        disconnect();
        throw NetworkError(__func__, "bind",
                           std::string("Ошибка привязки сокета: ") + std::strerror(err));
    }

    std::unique_ptr<sockaddr_in> serv_addr(new sockaddr_in{});
    serv_addr->sin_family = AF_INET;
    serv_addr->sin_port = htons(port);

    if (inet_pton(AF_INET, address.c_str(), &serv_addr->sin_addr) != 1) {
        struct addrinfo hints{};
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        struct addrinfo* res = nullptr;
        int gai = getaddrinfo(address.c_str(), nullptr, &hints, &res);
        if (gai != 0 || res == nullptr) {
            disconnect();
            throw NetworkError(__func__, "address=" + address,
                               std::string("Неверный адрес сервера: ") + gai_strerror(gai));
        }
        serv_addr->sin_addr = reinterpret_cast<sockaddr_in*>(res->ai_addr)->sin_addr;
        freeaddrinfo(res);
    }

    rc = ::connect(s, reinterpret_cast<const sockaddr*>(serv_addr.get()), sizeof(sockaddr_in));
    if (rc == -1) {
        int err = errno;
        disconnect();
        throw NetworkError(__func__, "address=" + address + ", port=" + std::to_string(port),
                           std::string("Ошибка подключения к серверу: ") + std::strerror(err));
    }
}

void Communicator::auth()
{
    std::string salt_16 = generateSalt();
    std::string hash_16 = computeHash(salt_16, password);
    std::string msg = login + salt_16 + hash_16;

    sendAll(msg.c_str(), msg.length());

    char buf[64];
    ssize_t rc = recv(s, buf, sizeof(buf), 0);
    if (rc < 0) {
        throw NetworkError(__func__, "login=" + login,
                           std::string("Ошибка получения ответа аутентификации: ") +
                               std::strerror(errno));
    }
    if (rc == 0) {
        throw AuthError(__func__, "login=" + login,
                        "Сервер разорвал соединение при аутентификации");
    }

    std::string answer(buf, static_cast<size_t>(rc));
    if (answer != "OK") {
        throw AuthError(__func__, "login=" + login + ", response=" + answer,
                        "Ошибка аутентификации на сервере");
    }
}

std::vector<uint64_t> Communicator::request(const BinaryData& data)
{
    uint32_t vectorCount = static_cast<uint32_t>(data.size());
    sendAll(&vectorCount, sizeof(vectorCount));

    std::vector<uint64_t> results;
    results.reserve(vectorCount);

    for (const auto& vect : data) {
        uint32_t vectSize = static_cast<uint32_t>(vect.size());
        sendAll(&vectSize, sizeof(vectSize));

        if (vectSize > 0) {
            sendAll(vect.data(), vect.size() * sizeof(uint64_t));
        }

        uint64_t res = 0;
        recvAll(&res, sizeof(res));
        results.push_back(res);
    }

    return results;
}

void Communicator::disconnect()
{
    if (s >= 0) {
        close(s);
        s = -1;
    }
}
