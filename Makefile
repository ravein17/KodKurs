CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS = -lcryptopp

TARGET = vclient
SRCS = main.cpp interface.cpp datareader.cpp datawriter.cpp communicator.cpp
OBJS = $(SRCS:.cpp=.o)

TEST_TARGET = tests
TEST_OBJS = tests.o interface.o datareader.o datawriter.o communicator.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_TARGET): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) -lUnitTest++

test: $(TEST_TARGET)
	./$(TEST_TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) tests.o $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
