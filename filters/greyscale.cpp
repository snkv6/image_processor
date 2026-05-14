#include "greyscale.h"

Image Greyscale::Apply(Image& image) const {

    size_t height = image.GetHeight();
    size_t width = image.GetWidth();

    Image greyscale_image(width, height);

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            Pixel pixel = image.GetPixel(x, y);
            double grey = pixel.red * REDCOEF + pixel.green * GREENCOEF + pixel.blue * BLUECOEF;

            Pixel grey_pixel(grey, grey, grey);

            greyscale_image.SetPixel(x, y, grey_pixel);
        }
    }
    return greyscale_image;
}