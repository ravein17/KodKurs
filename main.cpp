/** @file
 * @author Новичков А.В.
 * @version 1.0
 * @date 01.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Главный модуль сетевого клиента vclient.
 */
#include "communicator.h"
#include "datareader.h"
#include "datawriter.h"
#include "interface.h"

#include <iostream>

/**
 * @brief Точка входа в клиентскую программу.
 * @details Последовательно выполняет разбор параметров командной строки,
 * чтение входного двоичного файла и файла конфигурации, сетевой обмен с сервером
 * и сохранение результатов в выходной файл, перехватывая возникающие исключения.
 * @param [in] argc Количество аргументов командной строки.
 * @param [in] argv Массив аргументов командной строки.
 * @return 0 при успешном выполнении или выводе справки; 1 при возникновении ошибки.
 */
int main(int argc, char* argv[])
{
    try {
        UserInterface iface;
        if (!iface.Parser(argc, argv)) {
            std::cout << iface.getDescription();
            return 0;
        }

        Params params = iface.getParams();

        DataReader reader(params.inFileName);
        BinaryData data = reader.read();

        auto creds = DataReader::readCredentials(params.configFileName);

        Communicator comm(params.address, params.port, creds.first, creds.second);
        comm.connect();
        comm.auth();
        auto answer = comm.request(data);
        comm.disconnect();

        DataWriter writer(params.outFileName);
        writer.save(answer);

        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
