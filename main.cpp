#include "config.hpp"
#include "orbit.hpp"
#include "render.hpp"
#include "color.hpp"
#include "image.hpp"

#include <vector>
#include <string>
#include <cstdlib>
#include <iostream>

int main(int argc, char *argv[])
{
    // get zoom from args
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <zoom>" << std::endl;
        return 1;
    }
    std::string zoom_str = argv[1];

    Config cfg;
    cfg.width = 1920;
    cfg.height = 1080;
    cfg.iterations = 1000;
    cfg.center_real = "-0.7436447860";
    cfg.center_imaginary = "0.1318252536";
    cfg.zoom = zoom_str;
    cfg.precision_bits = 64;
    cfg.output = "mandelbrot.png";

    RefOrbit ref = compute_ref_orbit(cfg);

    double pixel_size = std::stod(cfg.zoom) / cfg.width;

    std::vector<RGB> pixels(cfg.width * cfg.height);

#pragma omp parallel for schedule(dynamic, 1) collapse(2)
    for (int py = 0; py < cfg.height; py++)
        for (int px = 0; px < cfg.width; px++)
            pixels[py * cfg.width + px] =
                escape_to_color(render_pixel(px, py, pixel_size, ref, cfg),
                                cfg.iterations);

    write_png(cfg.output, pixels, cfg.width, cfg.height);

    return 0;
}
