/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Реализация модуля чтения входных данных и файла конфигурации.
 */
#include "datareader.h"
#include "errors.h"

DataReader::DataReader(const std::string& name) : fileName(name)
{
    f.open(name, std::ios::binary);
    if (!f.is_open()) {
        throw IOError(__func__, "file=" + fileName, "Не удалось открыть файл исходных данных");
    }
}

BinaryData DataReader::read()
{
    f.seekg(0, std::ios::end);
    std::streamoff fileSize = f.tellg();
    f.seekg(0, std::ios::beg);

    uint32_t vectorCount = 0;
    f.read(reinterpret_cast<char*>(&vectorCount), sizeof(vectorCount));
    if (!f) {
        throw IOError(__func__, "file=" + fileName, "Ошибка чтения количества векторов");
    }

    BinaryData result;
    result.reserve(vectorCount);

    for (uint32_t i = 0; i < vectorCount; ++i) {
        uint32_t vectSize = 0;
        f.read(reinterpret_cast<char*>(&vectSize), sizeof(vectSize));
        if (!f) {
            throw IOError(__func__, "file=" + fileName + ", vector_index=" + std::to_string(i),
                          "Ошибка чтения размера вектора");
        }

        std::streamoff pos = f.tellg();
        uint64_t bytesNeeded = static_cast<uint64_t>(vectSize) * sizeof(uint64_t);
        if (pos < 0 || static_cast<uint64_t>(fileSize - pos) < bytesNeeded) {
            throw IOError(__func__,
                          "file=" + fileName + ", vector_index=" + std::to_string(i) +
                              ", vector_size=" + std::to_string(vectSize),
                          "Недостаточно данных в файле (нарушена структура файла)");
        }

        std::vector<uint64_t> vect(vectSize);
        if (vectSize > 0) {
            f.read(reinterpret_cast<char*>(vect.data()), bytesNeeded);
            if (!f) {
                throw IOError(__func__,
                              "file=" + fileName + ", vector_index=" + std::to_string(i),
                              "Ошибка чтения элементов вектора");
            }
        }
        result.push_back(std::move(vect));
    }

    return result;
}

std::pair<std::string, std::string> DataReader::readCredentials(const std::string& configPath)
{
    std::ifstream auth_file(configPath);
    if (!auth_file.is_open()) {
        throw IOError(__func__, "config=" + configPath,
                      "Не удалось открыть файл с логином и паролем");
    }

    std::string line;
    if (!std::getline(auth_file, line)) {
        throw IOError(__func__, "config=" + configPath, "Файл конфигурации пуст");
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    size_t pos = line.find(':');
    if (pos == std::string::npos || pos == 0 || pos + 1 >= line.size()) {
        throw IOError(__func__, "config=" + configPath,
                      "Неверный формат файла (ожидается LOGIN:PASSWORD)");
    }

    std::string login = line.substr(0, pos);
    std::string pass = line.substr(pos + 1);
    return {login, pass};
}
