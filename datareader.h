#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

typedef std::vector<std::vector<uint64_t>> BinaryData;

class DataReader {
private:
    std::ifstream f;
    std::string fileName;

public:
    DataReader() = delete;
    explicit DataReader(const std::string& name);
    BinaryData read();
    static std::pair<std::string, std::string> readCredentials(const std::string& configPath);
};
