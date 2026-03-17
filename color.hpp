#pragma once

#include "config.hpp"
#include <cstdint>
#include <cmath>

struct EscapeResult
{
    size_t n;    // iteration it escaped at, or max_iter if interior
    double z_re; // final (Z + e) real part — for smooth coloring
    double z_im; // final (Z + e) imag part
};

struct RGB
{
    uint8_t r, g, b;
};

RGB escape_to_color(const EscapeResult &e, size_t max_iter)
{
    if (e.n == max_iter)
    {
        return {0, 0, 0}; // black for interior points}
    }

    double log_zn = log(e.z_re * e.z_re + e.z_im * e.z_im) / 2.0;
    double nu = log(log_zn / log(2.0)) / log(2.0);
    double smooth = e.n + 1 - nu;

    // cosine palette: color = a + b * cos(2pi * (c * t + d))
    double t = smooth / 64.0;
    auto ch = [&](double c, double d) -> uint8_t
    {
        return static_cast<uint8_t>(255.0 * std::max(0.0, std::min(1.0, 0.5 + 0.5 * std::cos(2.0 * M_PI * (c * t + d)))));
    };
    return {ch(1.0, 0.0), ch(1.0, 0.33), ch(1.0, 0.67)};
}
