/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл с иерархией классов исключений программы.
 */
#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief Базовый класс ошибок программы.
 * @details Формирует диагностическое сообщение, содержащее тип ошибки,
 * имя функции, значения параметров и описание причины ошибки.
 */
class ProgramError : public std::runtime_error {
public:
    /**
     * @brief Конструктор базового исключения.
     * @param [in] type Тип возникшей ошибки.
     * @param [in] func Имя функции, в которой произошла ошибка.
     * @param [in] params Параметры и переменные, приведшие к ошибке.
     * @param [in] message Текстовое описание ошибки.
     */
    ProgramError(const std::string& type,
                 const std::string& func,
                 const std::string& params,
                 const std::string& message)
        : std::runtime_error("Type: " + type +
                             "\nFunction: " + func +
                             "\nParams: " + params +
                             "\nMessage: " + message) {}
};

/**
 * @brief Исключение при ошибках пользовательского интерфейса.
 * @details Возбуждается при неверных, неизвестных или отсутствующих
 * параметрах командной строки.
 */
class InterfaceError : public ProgramError {
public:
    /**
     * @brief Конструктор ошибки интерфейса.
     * @param [in] func Имя функции.
     * @param [in] params Параметры, вызвавшие ошибку.
     * @param [in] message Сообщение об ошибке.
     */
    InterfaceError(const std::string& func,
                   const std::string& params,
                   const std::string& message)
        : ProgramError("InterfaceError", func, params, message) {}
};

/**
 * @brief Исключение при ошибках ввода-вывода.
 * @details Возбуждается при невозможности открыть, прочитать или записать
 * файлы исходных данных, результатов или конфигурации.
 */
class IOError : public ProgramError {
public:
    /**
     * @brief Конструктор ошибки ввода-вывода.
     * @param [in] func Имя функции.
     * @param [in] params Имя файла и параметры операции.
     * @param [in] message Сообщение об ошибке.
     */
    IOError(const std::string& func,
            const std::string& params,
            const std::string& message)
        : ProgramError("IOError", func, params, message) {}
};

/**
 * @brief Исключение при ошибках аутентификации на сервере.
 * @details Возбуждается при получении ответа ERR от сервера или разрыве
 * соединения в фазе аутентификации.
 */
class AuthError : public ProgramError {
public:
    /**
     * @brief Конструктор ошибки аутентификации.
     * @param [in] func Имя функции.
     * @param [in] params Логин и ответ сервера.
     * @param [in] message Сообщение об ошибке.
     */
    AuthError(const std::string& func,
              const std::string& params,
              const std::string& message)
        : ProgramError("AuthError", func, params, message) {}
};

/**
 * @brief Исключение при сетевых ошибках.
 * @details Возбуждается при сбоях создания сокета, привязки, подключения,
 * отправки или приема данных по TCP.
 */
class NetworkError : public ProgramError {
public:
    /**
     * @brief Конструктор сетевой ошибки.
     * @param [in] func Имя функции.
     * @param [in] params Сетевые параметры и счетчики байт.
     * @param [in] message Сообщение об ошибке.
     */
    NetworkError(const std::string& func,
                 const std::string& params,
                 const std::string& message)
        : ProgramError("NetworkError", func, params, message) {}
};
