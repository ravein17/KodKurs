#pragma once

#include <stdexcept>
#include <string>

class ProgramError : public std::runtime_error {
public:
    ProgramError(const std::string& type,
                 const std::string& func,
                 const std::string& params,
                 const std::string& message)
        : std::runtime_error("Type: " + type +
                             "\nFunction: " + func +
                             "\nParams: " + params +
                             "\nMessage: " + message) {}
};

class InterfaceError : public ProgramError {
public:
    InterfaceError(const std::string& func,
                   const std::string& params,
                   const std::string& message)
        : ProgramError("InterfaceError", func, params, message) {}
};

class IOError : public ProgramError {
public:
    IOError(const std::string& func,
            const std::string& params,
            const std::string& message)
        : ProgramError("IOError", func, params, message) {}
};

class AuthError : public ProgramError {
public:
    AuthError(const std::string& func,
              const std::string& params,
              const std::string& message)
        : ProgramError("AuthError", func, params, message) {}
};

class NetworkError : public ProgramError {
public:
    NetworkError(const std::string& func,
                 const std::string& params,
                 const std::string& message)
        : ProgramError("NetworkError", func, params, message) {}
};
