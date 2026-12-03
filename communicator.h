/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл модуля сетевого взаимодействия и аутентификации.
 */
#pragma once

#include "datareader.h"

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief Класс для взаимодействия с сервером по протоколу TCP и выполнения аутентификации.
 * @details Реализует установку TCP-соединения, аутентификацию с клиентской 64-битной солью
 * и хэшированием SHA-256 через библиотеку Crypto++, а также двоичный обмен векторами.
 */
class Communicator {
private:
    std::string address;    ///< Сетевой адрес сервера
    uint16_t port;          ///< Порт сервера
    std::string login;      ///< Логин клиента
    std::string password;   ///< Пароль клиента
    int s = -1;             ///< Дескриптор TCP-сокета (-1, если соединение не открыто)

    /**
     * @brief Гарантированная отправка заданного числа байт в сокет.
     * @param [in] buf Указатель на буфер отправляемых данных.
     * @param [in] len Количество байт для отправки.
     * @throw NetworkError При ошибке системного вызова send.
     */
    void sendAll(const void* buf, size_t len);

    /**
     * @brief Гарантированный прием заданного числа байт из сокета.
     * @param [out] buf Указатель на буфер приема данных.
     * @param [in] len Ожидаемое количество байт.
     * @throw NetworkError При ошибке приема или разрыве соединения сервером.
     */
    void recvAll(void* buf, size_t len);

public:
    /**
     * @brief Запрещенный конструктор по умолчанию.
     */
    Communicator() = delete;

    /**
     * @brief Конструктор коммуникатора.
     * @param [in] address Сетевой адрес сервера.
     * @param [in] port Порт сервера.
     * @param [in] login Логин клиента.
     * @param [in] password Пароль клиента.
     */
    Communicator(const std::string& address,
                 uint16_t port,
                 const std::string& login,
                 const std::string& password);

    /**
     * @brief Деструктор, автоматически закрывающий сокет при необходимости.
     */
    ~Communicator();

    /**
     * @brief Генерация случайной 64-битной соли.
     * @details Формирует 8 случайных байт и кодирует их в 16 шестнадцатеричных
     * символов верхнего регистра (0-9, A-F).
     * @return Строка SALT16 длиной 16 символов.
     */
    static std::string generateSalt();

    /**
     * @brief Вычисление хэша SHA-256 от конкатенации SALT16 и пароля.
     * @param [in] salt_16 Строка соли (16 шестнадцатеричных символов).
     * @param [in] pass Пароль клиента.
     * @return Строка шестнадцатеричного представления хэша (64 символа, 0-9, A-F).
     */
    static std::string computeHash(const std::string& salt_16, const std::string& pass);

    /**
     * @brief Создание TCP-сокета, привязка и установка соединения с сервером.
     * @throw NetworkError При ошибке создания, привязки, разрешения адреса или подключения.
     */
    void connect();

    /**
     * @brief Выполнение текстовой аутентификации клиента на сервере.
     * @details Отправляет сообщение LOGIN || SALT16 || HASH_SHA-256 и проверяет ответ OK.
     * @throw AuthError Если сервер ответил ERR или разорвал соединение при проверке.
     * @throw NetworkError При ошибке сетевого обмена.
     */
    void auth();

    /**
     * @brief Передача числовых векторов на сервер и получение результатов вычислений.
     * @param [in] data Набор входных векторов типа uint64_t.
     * @return Вектор результатов вычислений типа uint64_t.
     * @throw NetworkError При сбое передачи или приема данных.
     */
    std::vector<uint64_t> request(const BinaryData& data);

    /**
     * @brief Завершение TCP-соединения и закрытие сокета.
     */
    void disconnect();
};
