#pragma once
#include <string>

class NestPresenter {
public:
    virtual ~NestPresenter() = default;
    virtual void present(const std::string& line) = 0;
};