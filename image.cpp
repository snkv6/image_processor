#include "image.h"

Image::Image(size_t width, size_t height) : width_(width), height_(height) {
    pixels_.resize(height, std::vector<Pixel>(width));
}

Pixel Image::GetPixel(size_t x, size_t y) const {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Invalid coordinates in GetPixel");
    }
    return pixels_[y][x];
}

void Image::SetPixel(size_t x, size_t y, Pixel pixel) {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Invalid coordinates in SetPixel");
    }
    pixels_[y][x] = pixel;
}

size_t Image::GetWidth() const {
    return width_;
}

size_t Image::GetHeight() const {
    return height_;
}