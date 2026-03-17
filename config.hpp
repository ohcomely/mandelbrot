#pragma once

#include <string>

struct Config
{
    int width;
    int height;
    size_t iterations;

    std::string center_real;
    std::string center_imaginary;
    std::string zoom;

    int precision_bits;
    std::string output;
};
