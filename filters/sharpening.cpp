#include "sharpening.h"
#include <algorithm>
#include <iostream>

Image Sharpening::Apply(Image& image) const {
    size_t height = image.GetHeight();
    size_t width = image.GetWidth();

    Image sharp_image(width, height);

    int new_x = 0;
    int new_y = 0;

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            Pixel sharp_pixel(0, 0, 0);
            for (int delta_y = -1; delta_y <= 1; ++delta_y) {
                for (int delta_x = -1; delta_x <= 1; ++delta_x) {
                    new_x = static_cast<int>(x) + delta_x;
                    new_y = static_cast<int>(y) + delta_y;
                    if (new_x < 0) {
                        new_x += 1;
                    } else if (new_x >= width) {
                        new_x -= 1;
                    }

                    if (new_y < 0) {
                        new_y += 1;
                    } else if (new_y >= height) {
                        new_y -= 1;
                    }
                    sharp_pixel += image.GetPixel(new_x, new_y) * matrix_[delta_x + 1][delta_y + 1];
                }
            }
            sharp_pixel.red = std::min(1.0, std::max(0.0, sharp_pixel.red));
            sharp_pixel.green = std::min(1.0, std::max(0.0, sharp_pixel.green));
            sharp_pixel.blue = std::min(1.0, std::max(0.0, sharp_pixel.blue));
            sharp_image.SetPixel(x, y, sharp_pixel);
        }
    }
    return sharp_image;
}