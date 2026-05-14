#include "crop.h"

Crop::Crop(size_t width, size_t height) : width_(width), height_(height) {
}

Image Crop::Apply(Image& image) const {
    size_t width = std::min(image.GetWidth(), width_);
    size_t height = std::min(image.GetHeight(), height_);

    Image crop_image(width, height);
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            const Pixel& pixel = image.GetPixel(x, y);
            crop_image.SetPixel(x, y, pixel);
        }
    }

    return crop_image;
}