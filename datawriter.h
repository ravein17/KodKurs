/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл модуля записи результатов в двоичный файл.
 */
#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

/**
 * @brief Класс для сохранения результатов вычислений в двоичный файл.
 * @details Записывает количество результатов в формате uint32_t (4 байта) и
 * сами значения в формате uint64_t (по 8 байт).
 */
class DataWriter {
private:
    std::ofstream f;        ///< Файловый поток для записи результатов
    std::string fileName;   ///< Имя выходного файла

public:
    /**
     * @brief Запрещенный конструктор по умолчанию.
     */
    DataWriter() = delete;

    /**
     * @brief Конструктор, открывающий файл для записи результатов.
     * @param [in] name Путь к выходному двоичному файлу.
     * @throw IOError Если файл не удалось создать или открыть для записи.
     */
    explicit DataWriter(const std::string& name);

    /**
     * @brief Сохранение массива результатов в открытый двоичный файл.
     * @param [in] results Вектор результатов типа uint64_t.
     * @throw IOError При ошибке записи в файл.
     */
    void save(const std::vector<uint64_t>& results);
};
