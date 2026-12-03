/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Реализация модуля пользовательского интерфейса командной строки.
 */
#include "interface.h"
#include "errors.h"

#include <cstdlib>
#include <sstream>
#include <unistd.h>

/**
 * @brief Раскрытие символа '~' в начале пути к файлу.
 * @param [in] path Исходный путь к файлу.
 * @return Путь с подставленным значением переменной окружения HOME.
 */
static std::string expandHome(const std::string& path)
{
    if (path.size() >= 2 && path[0] == '~' && path[1] == '/') {
        const char* home = std::getenv("HOME");
        if (home != nullptr) {
            return std::string(home) + path.substr(1);
        }
    }
    return path;
}

bool UserInterface::Parser(int argc, char* const argv[])
{
    if (argc <= 1) {
        return false;
    }

    params = Params();
    optind = 1;
    opterr = 0;

    int opt;
    while ((opt = getopt(argc, argv, ":ha:p:i:o:c:")) != -1) {
        switch (opt) {
        case 'h':
            return false;
        case 'a':
            params.address = optarg;
            break;
        case 'p': {
            try {
                size_t pos = 0;
                long p = std::stol(optarg, &pos);
                if (pos != std::string(optarg).size() || p <= 0 || p > 65535) {
                    throw InterfaceError(__func__, "port=" + std::string(optarg),
                                         "Некорректный номер порта (должен быть от 1 до 65535)");
                }
                params.port = static_cast<uint16_t>(p);
            } catch (const InterfaceError&) {
                throw;
            } catch (const std::exception&) {
                throw InterfaceError(__func__, "port=" + std::string(optarg),
                                     "Порт должен быть целым числом");
            }
            break;
        }
        case 'i':
            params.inFileName = optarg;
            break;
        case 'o':
            params.outFileName = optarg;
            break;
        case 'c':
            params.configFileName = optarg;
            break;
        case ':':
            throw InterfaceError(__func__, std::string("option=-") + static_cast<char>(optopt),
                                 "Отсутствует значение обязательного аргумента параметра");
        case '?':
            throw InterfaceError(__func__, std::string("option=-") + static_cast<char>(optopt),
                                 "Неизвестный параметр командной строки");
        }
    }

    if (optind < argc) {
        throw InterfaceError(__func__, "arg=" + std::string(argv[optind]),
                             "Лишний позиционный аргумент");
    }

    if (params.address.empty() || params.inFileName.empty() || params.outFileName.empty()) {
        std::string info = "address='" + params.address + "', input='" + params.inFileName +
                           "', output='" + params.outFileName + "'";
        throw InterfaceError(__func__, info,
                             "Не указаны обязательные параметры (-a, -i, -o)");
    }

    params.configFileName = expandHome(params.configFileName);
    return true;
}

std::string UserInterface::getDescription() const
{
    std::ostringstream ss;
    ss << "Использование: vclient -a <адрес> -i <входной_файл> -o <выходной_файл> [опции]\n"
       << "Обязательные параметры:\n"
       << "  -a <адрес>   Сетевой адрес сервера\n"
       << "  -i <файл>    Файл с исходными данными (двоичный)\n"
       << "  -o <файл>    Файл для сохранения результатов (двоичный)\n"
       << "Необязательные параметры:\n"
       << "  -p <порт>    Порт сервера (по умолчанию 33333)\n"
       << "  -c <файл>    Файл с логином и паролем (по умолчанию ~/.config/vclient.conf)\n"
       << "  -h           Вывод данной справки\n";
    return ss.str();
}
