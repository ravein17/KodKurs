#pragma once

#include "datareader.h"

#include <cstdint>
#include <string>
#include <vector>

class Communicator {
private:
    std::string address;
    uint16_t port;
    std::string login;
    std::string password;
    int s = -1;

    void sendAll(const void* buf, size_t len);
    void recvAll(void* buf, size_t len);

public:
    Communicator() = delete;
    Communicator(const std::string& address,
                 uint16_t port,
                 const std::string& login,
                 const std::string& password);
    ~Communicator();

    static std::string generateSalt();
    static std::string computeHash(const std::string& salt_16, const std::string& pass);

    void connect();
    void auth();
    std::vector<uint64_t> request(const BinaryData& data);
    void disconnect();
};
