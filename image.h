#pragma once

#include <vector>
#include <algorithm>
#include <stdexcept>

struct Pixel {
    double red;
    double green;
    double blue;

    Pixel() : red(0.0), green(0.0), blue(0.0) {
    }

    Pixel(double r, double g, double b) : red(r), green(g), blue(b) {
    }

    Pixel operator*(double value) const {
        return Pixel(red * value, green * value, blue * value);
    }

    Pixel& operator+=(const Pixel& other) {
        red += other.red;
        green += other.green;
        blue += other.blue;
        return *this;
    }
};

class Image {
public:
    Image(size_t width, size_t height);

    size_t GetWidth() const;
    size_t GetHeight() const;

    Pixel GetPixel(size_t x, size_t y) const;

    void SetPixel(size_t x, size_t y, Pixel pixel);

private:
    std::vector<std::vector<Pixel> > pixels_;
    size_t width_;
    size_t height_;
};