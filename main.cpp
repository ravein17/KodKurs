#include "communicator.h"
#include "datareader.h"
#include "datawriter.h"
#include "interface.h"

#include <iostream>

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
