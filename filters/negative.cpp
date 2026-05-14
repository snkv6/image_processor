#include "negative.h"

Image Negative::Apply(Image& image) const {
    size_t height = image.GetHeight();
    size_t width = image.GetWidth();

    Image negative_image(width, height);

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            const Pixel& pixel = image.GetPixel(x, y);
            Pixel negative_pixel(1.0 - pixel.red, 1.0 - pixel.green, 1.0 - pixel.blue);

            negative_image.SetPixel(x, y, negative_pixel);
        }
    }
    return negative_image;
}