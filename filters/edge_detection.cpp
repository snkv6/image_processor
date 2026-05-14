#include "edge_detection.h"

EdgeDetection::EdgeDetection(double threshold) : threshold_(threshold) {
}

Image EdgeDetection::Apply(Image& image) const {
    Greyscale greyscale_filter;
    image = greyscale_filter.Apply(image);

    size_t height = image.GetHeight();
    size_t width = image.GetWidth();

    Image edge_image(width, height);

    int new_x = 0;
    int new_y = 0;

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            Pixel edge_pixel(0, 0, 0);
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
                    edge_pixel += image.GetPixel(new_x, new_y) * matrix_[delta_x + 1][delta_y + 1];
                }
            }
            if (edge_pixel.green > threshold_) {
                edge_pixel = {1, 1, 1};
            } else {
                edge_pixel = {0, 0, 0};
            }
            edge_image.SetPixel(x, y, edge_pixel);
        }
    }
    return edge_image;
}
