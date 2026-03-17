#pragma once

#include "config.hpp"
#include "orbit.hpp"
#include "color.hpp"

// struct RGB
// {
//     u_int8_t r;
//     u_int8_t g;
//     u_int8_t b;
// };

EscapeResult render_pixel(int px, int py, double pixel_size, const RefOrbit &orbit, const Config &config)
{
    // pixel size depending on the zoom
    double d_re = (px - config.width / 2.0) * pixel_size;
    double d_im = (py - config.height / 2.0) * pixel_size;

    double e_re = 0.0, e_im = 0.0;

    for (size_t n = 0; n < orbit.length; n++)
    {
        double Z_re = orbit.real[n];
        double Z_im = orbit.imaginary[n];

        // e_next = 2*Z*e + e^2 + d
        double new_re = 2 * (Z_re * e_re - Z_im * e_im) + e_re * e_re - e_im * e_im + d_re;
        double new_im = 2 * (Z_re * e_im + Z_im * e_re) + 2 * e_re * e_im + d_im;
        e_re = new_re;
        e_im = new_im;

        // escape check on the full point Z + e
        double f_re = Z_re + e_re;
        double f_im = Z_im + e_im;
        if (f_re * f_re + f_im * f_im > 4.0)
            return {n, f_re, f_im};
    }

    return {config.iterations, 0, 0};
}
