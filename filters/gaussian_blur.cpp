#include "gaussian_blur.h"

GaussianBlur::GaussianBlur(double sigma) : sigma_(sigma) {
}

Image GaussianBlur::Apply(Image& image) const {

    int radius = std::ceil(3 * sigma_);
    std::vector<double> kernel(2 * radius + 1);
    double sum = 0;

    for (int i = -radius; i <= radius; ++i) {
        kernel[i + radius] = std::exp(-pow(i, 2) / (2 * pow(sigma_, 2)));
        sum += kernel[i + radius];
    }

    for (size_t i = 0; i < kernel.size(); ++i) {
        kernel[i] /= sum;
    }

    size_t height = image.GetHeight();
    size_t width = image.GetWidth();

    int new_x = 0;
    int new_y = 0;
    double factor = 0;

    Image blur_image = image;

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            Pixel new_pixel(0, 0, 0);

            for (int delta_x = -radius; delta_x <= radius; ++delta_x) {
                new_x = std::max(0, std::min(static_cast<int>(x) + delta_x, static_cast<int>(width) - 1));
                Pixel temp_pixel = image.GetPixel(new_x, y);
                factor = kernel[delta_x + radius];
                new_pixel += temp_pixel * factor;
            }
            new_pixel.red = std::max(0.0, std::min(1.0, new_pixel.red));
            new_pixel.green = std::max(0.0, std::min(1.0, new_pixel.green));
            new_pixel.blue = std::max(0.0, std::min(1.0, new_pixel.blue));
            blur_image.SetPixel(x, y, new_pixel);
        }
    }

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            Pixel new_pixel(0, 0, 0);

            for (int delta_y = -radius; delta_y <= radius; ++delta_y) {
                new_y = std::max(0, std::min(static_cast<int>(y) + delta_y, static_cast<int>(height) - 1));
                Pixel temp_pixel = blur_image.GetPixel(x, new_y);
                factor = kernel[delta_y + radius];
                new_pixel += temp_pixel * factor;
            }
            new_pixel.red = std::max(0.0, std::min(1.0, new_pixel.red));
            new_pixel.green = std::max(0.0, std::min(1.0, new_pixel.green));
            new_pixel.blue = std::max(0.0, std::min(1.0, new_pixel.blue));
            blur_image.SetPixel(x, y, new_pixel);
        }
    }

    return blur_image;
}