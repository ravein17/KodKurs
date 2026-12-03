/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл модуля чтения входных данных и файла конфигурации.
 */
#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

/**
 * @brief Тип данных для хранения набора числовых векторов типа uint64_t.
 */
typedef std::vector<std::vector<uint64_t>> BinaryData;

/**
 * @brief Класс для чтения исходных векторов и учетных данных из файлов.
 * @details Открывает двоичный файл в конструкторе и считывает набор векторов
 * типа uint64_t, а также предоставляет статический метод чтения файла конфигурации.
 */
class DataReader {
private:
    std::ifstream f;        ///< Файловый поток для чтения двоичных данных
    std::string fileName;   ///< Имя открытого файла

public:
    /**
     * @brief Запрещенный конструктор по умолчанию.
     */
    DataReader() = delete;

    /**
     * @brief Конструктор, открывающий двоичный файл с исходными данными.
     * @param [in] name Путь к двоичному файлу.
     * @throw IOError Если файл не удалось открыть.
     */
    explicit DataReader(const std::string& name);

    /**
     * @brief Чтение числовых векторов из открытого двоичного файла.
     * @return Контейнер BinaryData с прочитанными векторами.
     * @throw IOError При ошибке чтения или нарушении структуры файла.
     */
    BinaryData read();

    /**
     * @brief Чтение логина и пароля из файла конфигурации формата LOGIN:PASSWORD.
     * @param [in] configPath Путь к файлу конфигурации.
     * @return Пара строк {login, password}.
     * @throw IOError Если файл отсутствует, пуст или имеет неверный формат.
     */
    static std::pair<std::string, std::string> readCredentials(const std::string& configPath);
};
