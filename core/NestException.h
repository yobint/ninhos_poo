#pragma once
#include <stdexcept>
#include <string>

class NestException : public std::runtime_error {
public:
    explicit NestException(const std::string& msg) : std::runtime_error(msg) {}
};

class InvalidNestException : public NestException {
    int badEggs_;
public:
    InvalidNestException(const std::string& msg, int badEggs)
        : NestException(msg), badEggs_(badEggs) {}
    int badEggs() const { return badEggs_; }
};