#pragma once

#include "color.hpp"
#include <vector>
#include <png.h>

void write_png(const std::string &path, const std::vector<RGB> &pixels, int width, int height)
{

    static_assert(sizeof(RGB) == 3);

    // using libpng to write the image
    FILE *fp = fopen(path.c_str(), "wb");

    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png_create_info_struct(png);

    // hooking it up
    png_init_io(png, fp);

    // set image metadaata
    png_set_IHDR(png, info, width, height, 8,
                 PNG_COLOR_TYPE_RGB,
                 PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);
    png_write_info(png, info);

    // write pixel data
    std::vector<png_bytep> rows(height);
    for (int y = 0; y < height; y++)
    {
        rows[y] = (png_bytep)(pixels.data() + y * width);
    }

    png_write_image(png, rows.data());
    png_write_end(png, nullptr);

    // cleanup
    png_destroy_write_struct(&png, &info);
    fclose(fp);
}