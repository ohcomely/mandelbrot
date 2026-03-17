#pragma once

#include <vector>
#include "config.hpp"
#include <mpfr.h>

struct RefOrbit
{
    std::vector<double> real;
    std::vector<double> imaginary;
    int length;
};

RefOrbit compute_ref_orbit(const Config &cfg)
{
    // Convert the center to mpfr_t
    mpfr_t center_real, center_imaginary;
    mpfr_init2(center_real, cfg.precision_bits); // mpfr_prec_t is long
    mpfr_init2(center_imaginary, cfg.precision_bits);

    mpfr_set_str(center_real, cfg.center_real.c_str(), 10, MPFR_RNDN);
    mpfr_set_str(center_imaginary, cfg.center_imaginary.c_str(), 10, MPFR_RNDN);

    // z = zr + zi*i, starting at 0
    mpfr_t zr, zi, zr2, zi2, tmp;
    mpfr_init2(zr, cfg.precision_bits);
    mpfr_init2(zi, cfg.precision_bits);
    mpfr_init2(zr2, cfg.precision_bits);
    mpfr_init2(zi2, cfg.precision_bits);
    mpfr_init2(tmp, cfg.precision_bits);

    mpfr_set_d(zr, 0.0, MPFR_RNDN);
    mpfr_set_d(zi, 0.0, MPFR_RNDN);

    std::vector<double> real(cfg.iterations);
    std::vector<double> imaginary(cfg.iterations);
    int length = 0;

    for (size_t i = 0; i < cfg.iterations; i++)
    {
        // store current iterate before advancing
        real[i] = mpfr_get_d(zr, MPFR_RNDN);
        imaginary[i] = mpfr_get_d(zi, MPFR_RNDN);
        length++;

        // compute zr^2 and zi^2 once; reuse for both components
        mpfr_sqr(zr2, zr, MPFR_RNDN);
        mpfr_sqr(zi2, zi, MPFR_RNDN);

        // bailout: |z|^2 = zr^2 + zi^2 > 4
        mpfr_add(tmp, zr2, zi2, MPFR_RNDN);
        if (mpfr_cmp_d(tmp, 4.0) > 0)
            break;

        // new_zi = 2*zr*zi + ci
        //        = (zr+zi)^2 - zr^2 - zi^2 + ci   (saves one multiplication)
        mpfr_add(tmp, zr, zi, MPFR_RNDN);
        mpfr_sqr(tmp, tmp, MPFR_RNDN);
        mpfr_sub(tmp, tmp, zr2, MPFR_RNDN);
        mpfr_sub(tmp, tmp, zi2, MPFR_RNDN);
        mpfr_add(tmp, tmp, center_imaginary, MPFR_RNDN);

        // new_zr = zr^2 - zi^2 + cr
        mpfr_sub(zr, zr2, zi2, MPFR_RNDN);
        mpfr_add(zr, zr, center_real, MPFR_RNDN);

        mpfr_set(zi, tmp, MPFR_RNDN);
    }

    mpfr_clear(zr);
    mpfr_clear(zi);
    mpfr_clear(zr2);
    mpfr_clear(zi2);
    mpfr_clear(tmp);
    mpfr_clear(center_real);
    mpfr_clear(center_imaginary);

    real.resize(length);
    imaginary.resize(length);

    return RefOrbit{real, imaginary, length};
}