#include <UnitTest++/UnitTest++.h>

#include "communicator.h"
#include "datareader.h"
#include "datawriter.h"
#include "errors.h"
#include "interface.h"

#include <cctype>
#include <cstdio>
#include <fstream>

#define FILE_NAME "test_data.bin"
#define OUT_FILE_NAME "test_out.bin"
#define CONF_FILE_NAME "test_auth.conf"

SUITE(HelpTest)
{
    TEST(NoParams) {
        UserInterface iface;
        const char* argv[] = {"test", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(!iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK(!iface.getDescription().empty());
    }

    TEST(ShortHelp) {
        UserInterface iface;
        const char* argv[] = {"test", "-h", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(!iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK(!iface.getDescription().empty());
    }

    TEST(HelpAndAddress) {
        UserInterface iface;
        const char* argv[] = {"test", "-h", "-a", "127.0.0.1", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(!iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK(!iface.getDescription().empty());
    }

    TEST(AddressAndHelp) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", "127.0.0.1", "-h", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(!iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK(!iface.getDescription().empty());
    }
}

SUITE(WorkParamsTest)
{
    TEST(RequiredParamsDefaults) {
        UserInterface iface;
        std::string addr("127.0.0.1");
        std::string inFile("in.bin");
        std::string outFile("out.bin");
        const char* argv[] = {"test",
                              "-a", addr.c_str(),
                              "-i", inFile.c_str(),
                              "-o", outFile.c_str(),
                              nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK_EQUAL(iface.getParams().address, addr);
        CHECK_EQUAL(iface.getParams().port, 33333);
        CHECK_EQUAL(iface.getParams().inFileName, inFile);
        CHECK_EQUAL(iface.getParams().outFileName, outFile);
        CHECK(!iface.getParams().configFileName.empty());
    }

    TEST(AllParams) {
        UserInterface iface;
        std::string addr("localhost");
        std::string port("43184");
        std::string inFile("a.bin");
        std::string outFile("b.bin");
        std::string conf("my.conf");
        const char* argv[] = {"test",
                              "-a", addr.c_str(),
                              "-p", port.c_str(),
                              "-i", inFile.c_str(),
                              "-o", outFile.c_str(),
                              "-c", conf.c_str(),
                              nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK_EQUAL(iface.getParams().address, addr);
        CHECK_EQUAL(iface.getParams().port, 43184);
        CHECK_EQUAL(iface.getParams().inFileName, inFile);
        CHECK_EQUAL(iface.getParams().outFileName, outFile);
        CHECK_EQUAL(iface.getParams().configFileName, conf);
    }

    TEST(AllParamsPermuted) {
        UserInterface iface;
        const char* argv[] = {"test",
                              "-c", "c.conf",
                              "-o", "out.bin",
                              "-i", "in.bin",
                              "-p", "12345",
                              "-a", "192.168.0.1",
                              nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        REQUIRE CHECK(iface.Parser(argc, const_cast<char* const*>(argv)));
        CHECK_EQUAL(iface.getParams().address, "192.168.0.1");
        CHECK_EQUAL(iface.getParams().port, 12345);
        CHECK_EQUAL(iface.getParams().inFileName, "in.bin");
        CHECK_EQUAL(iface.getParams().outFileName, "out.bin");
        CHECK_EQUAL(iface.getParams().configFileName, "c.conf");
    }
}

SUITE(ExceptionTest)
{
    TEST(MissingAddress) {
        UserInterface iface;
        const char* argv[] = {"test", "-i", "a.bin", "-o", "b.bin", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }

    TEST(MissingInput) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", "127.0.0.1", "-o", "b.bin", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }

    TEST(MissingOutput) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "a.bin", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }

    TEST(NoParamValue) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }

    TEST(UnknownParam) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "a.bin", "-o", "b.bin", "-v", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }

    TEST(BadPortString) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "abc", "-i", "a.bin", "-o", "b.bin", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }

    TEST(BadPortRange) {
        UserInterface iface;
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "70000", "-i", "a.bin", "-o", "b.bin", nullptr};
        int argc = sizeof argv / sizeof nullptr - 1;
        CHECK_THROW(iface.Parser(argc, const_cast<char* const*>(argv)), InterfaceError);
    }
}

struct EmptyFile {
    EmptyFile() {
        std::ofstream f(FILE_NAME, std::ios::binary);
    }
    ~EmptyFile() {
        std::remove(FILE_NAME);
    }
};

struct DataVectors {
    BinaryData writed_data{{1, 2, 3}, {100, 200}, {100000000000ULL}};
    DataVectors() {
        uint32_t size = writed_data.size();
        char* size_ptr = reinterpret_cast<char*>(&size);
        std::ofstream f(FILE_NAME, std::ios::binary);
        f.write(size_ptr, sizeof size);
        for (auto vect : writed_data) {
            size = vect.size();
            f.write(size_ptr, sizeof size);
            for (auto data : vect) {
                f.write(reinterpret_cast<char*>(&data), sizeof data);
            }
        }
    }
    ~DataVectors() {
        std::remove(FILE_NAME);
    }
};

struct ZeroVectors {
    BinaryData writed_data{};
    ZeroVectors() {
        uint32_t size = 0;
        std::ofstream f(FILE_NAME, std::ios::binary);
        f.write(reinterpret_cast<char*>(&size), sizeof size);
    }
    ~ZeroVectors() {
        std::remove(FILE_NAME);
    }
};

struct EmptyVectors {
    BinaryData writed_data{{}, {}};
    EmptyVectors() {
        uint32_t size = writed_data.size();
        char* size_ptr = reinterpret_cast<char*>(&size);
        std::ofstream f(FILE_NAME, std::ios::binary);
        f.write(size_ptr, sizeof size);
        for (auto vect : writed_data) {
            size = vect.size();
            f.write(size_ptr, sizeof size);
        }
    }
    ~EmptyVectors() {
        std::remove(FILE_NAME);
    }
};

struct BrokenFile {
    BinaryData writed_data{{1, 2}, {3}};
    BrokenFile() {
        uint32_t size = writed_data.size() + 1;
        char* size_ptr = reinterpret_cast<char*>(&size);
        std::ofstream f(FILE_NAME, std::ios::binary);
        f.write(size_ptr, sizeof size);
        for (auto vect : writed_data) {
            size = vect.size();
            f.write(size_ptr, sizeof size);
            for (auto data : vect) {
                f.write(reinterpret_cast<char*>(&data), sizeof data);
            }
        }
    }
    ~BrokenFile() {
        std::remove(FILE_NAME);
    }
};

struct ValidConfig {
    ValidConfig() {
        std::ofstream f(CONF_FILE_NAME);
        f << "user:P@ssW0rd\n";
    }
    ~ValidConfig() {
        std::remove(CONF_FILE_NAME);
    }
};

struct InvalidConfig {
    InvalidConfig() {
        std::ofstream f(CONF_FILE_NAME);
        f << "user_without_password\n";
    }
    ~InvalidConfig() {
        std::remove(CONF_FILE_NAME);
    }
};

SUITE(DataReaderTest)
{
    TEST(NoFileTest) {
        CHECK_THROW(DataReader r("notfound.bin"), IOError);
    }

    TEST_FIXTURE(EmptyFile, EmptyFileTest) {
        DataReader r(FILE_NAME);
        CHECK_THROW(r.read(), IOError);
    }

    TEST_FIXTURE(DataVectors, DataVectorsTest) {
        DataReader r(FILE_NAME);
        auto readed_data = r.read();
        CHECK(writed_data == readed_data);
    }

    TEST_FIXTURE(ZeroVectors, ZeroVectorsTest) {
        DataReader r(FILE_NAME);
        auto readed_data = r.read();
        CHECK(writed_data == readed_data);
    }

    TEST_FIXTURE(EmptyVectors, EmptyVectorsTest) {
        DataReader r(FILE_NAME);
        auto readed_data = r.read();
        CHECK(writed_data == readed_data);
    }

    TEST_FIXTURE(BrokenFile, BrokenFileTest) {
        DataReader r(FILE_NAME);
        CHECK_THROW(r.read(), IOError);
    }

    TEST_FIXTURE(ValidConfig, ValidCredentialsTest) {
        auto creds = DataReader::readCredentials(CONF_FILE_NAME);
        CHECK_EQUAL(creds.first, "user");
        CHECK_EQUAL(creds.second, "P@ssW0rd");
    }

    TEST(NoConfigFileTest) {
        CHECK_THROW(DataReader::readCredentials("no_such_config.conf"), IOError);
    }

    TEST_FIXTURE(InvalidConfig, InvalidConfigFormatTest) {
        CHECK_THROW(DataReader::readCredentials(CONF_FILE_NAME), IOError);
    }
}

SUITE(DataWriterTest)
{
    TEST(OpenErrorTest) {
        CHECK_THROW(DataWriter w("/nonexistent_dir_12345/out.bin"), IOError);
    }

    TEST(SaveResultsTest) {
        std::vector<uint64_t> writed_results{10, 200, 300000000000ULL};
        {
            DataWriter w(OUT_FILE_NAME);
            w.save(writed_results);
        }

        std::ifstream f(OUT_FILE_NAME, std::ios::binary);
        REQUIRE CHECK(f.is_open());
        uint32_t count = 0;
        f.read(reinterpret_cast<char*>(&count), sizeof count);
        REQUIRE CHECK_EQUAL(count, writed_results.size());

        std::vector<uint64_t> readed_results(count);
        f.read(reinterpret_cast<char*>(readed_results.data()), count * sizeof(uint64_t));
        CHECK(writed_results == readed_results);
        std::remove(OUT_FILE_NAME);
    }

    TEST(SaveEmptyResultsTest) {
        std::vector<uint64_t> writed_results{};
        {
            DataWriter w(OUT_FILE_NAME);
            w.save(writed_results);
        }

        std::ifstream f(OUT_FILE_NAME, std::ios::binary);
        REQUIRE CHECK(f.is_open());
        uint32_t count = 1;
        f.read(reinterpret_cast<char*>(&count), sizeof count);
        CHECK_EQUAL(count, 0u);
        std::remove(OUT_FILE_NAME);
    }
}

SUITE(AuthTest)
{
    TEST(SaltFormatAndUniquenessTest) {
        std::string salt1 = Communicator::generateSalt();
        std::string salt2 = Communicator::generateSalt();
        CHECK_EQUAL(salt1.size(), 16u);
        CHECK_EQUAL(salt2.size(), 16u);
        CHECK(salt1 != salt2);
        for (unsigned char c : salt1) {
            CHECK(std::isdigit(c) || (c >= 'A' && c <= 'F'));
        }
    }

    TEST(HashComputationTest) {
        std::string salt = "0123456789ABCDEF";
        std::string pass = "P@ssW0rd";
        std::string expected = "4A3FFEBDF88EE47F519099D3A0C82D06BF124234C4D53FA72FEB02C5695D2B3D";
        CHECK_EQUAL(Communicator::computeHash(salt, pass), expected);
    }

    TEST(HashReferenceFromManualTest) {
        std::string salt = "4F9C429F5C6884DB726445BE";
        std::string pass = "SupErP@$$w0rd";
        std::string expected = "9C67ABCFAD8E46E78F89173497800E5EE143D67C28765A60C947221E7114FF68";
        CHECK_EQUAL(Communicator::computeHash(salt, pass), expected);
    }
}

int main()
{
    return UnitTest::RunAllTests();
}
