/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Реализация модуля записи результатов в двоичный файл.
 */
#include "datawriter.h"
#include "errors.h"

DataWriter::DataWriter(const std::string& name) : fileName(name)
{
    f.open(name, std::ios::binary | std::ios::trunc);
    if (!f.is_open()) {
        throw IOError(__func__, "file=" + fileName, "Не удалось открыть файл для записи результатов");
    }
}

void DataWriter::save(const std::vector<uint64_t>& results)
{
    uint32_t count = static_cast<uint32_t>(results.size());
    f.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (!f) {
        throw IOError(__func__, "file=" + fileName, "Ошибка записи количества результатов");
    }

    if (!results.empty()) {
        f.write(reinterpret_cast<const char*>(results.data()),
                results.size() * sizeof(uint64_t));
        if (!f) {
            throw IOError(__func__, "file=" + fileName, "Ошибка записи результатов");
        }
    }
}
