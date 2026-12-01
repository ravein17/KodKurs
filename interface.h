#pragma once

#include <cstdint>
#include <string>

struct Params {
    std::string address;
    uint16_t port = 33333;
    std::string inFileName;
    std::string outFileName;
    std::string configFileName = "~/.config/vclient.conf";
};

class UserInterface {
private:
    Params params;

public:
    bool Parser(int argc, char* const argv[]);
    std::string getDescription() const;
    Params getParams() const {
        return params;
    }
};
