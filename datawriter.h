#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

class DataWriter {
private:
    std::ofstream f;
    std::string fileName;

public:
    DataWriter() = delete;
    explicit DataWriter(const std::string& name);
    void save(const std::vector<uint64_t>& results);
};
