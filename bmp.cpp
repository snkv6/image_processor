#include "bmp.h"

namespace fs = std::filesystem;

std::pair<Image, BMPfile> BMPfile::Read(const std::string &file_path) {

    if (!fs::exists(file_path)) {
        throw std::runtime_error("File does not exist: " + file_path);
    }

    std::ifstream file(file_path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + file_path);
    }

    BMPfile file_info;

    if (!file.read(reinterpret_cast<char *>(&file_info.bmphdr), sizeof(BMPHeader))) {
        throw std::runtime_error("Failed to read BMPheader");
    }

    if (!file.read(reinterpret_cast<char *>(&file_info.dibhdr), sizeof(DIBHeader))) {
        throw std::runtime_error("Failed to read DIBheader");
    }

    if (file_info.bmphdr.file_type != BMP_FILE_TYPE) {
        throw std::runtime_error("Invalid BMP file signature");
    }

    if (file_info.dibhdr.bits_per_pixel != BITS_PER_PIXEL || file_info.dibhdr.compression != COMPRESSION) {
        throw std::runtime_error("Only 24-bit uncompressed BMP files are supported");
    }

    Image image(file_info.dibhdr.width, std::abs(file_info.dibhdr.height));

    const size_t row_stride = image.GetWidth() * BYTES_PER_PIXEL;
    const size_t padding = (PADDING_SIZE - (row_stride % PADDING_SIZE)) % PADDING_SIZE;

    file.seekg(file_info.bmphdr.pixel_offset);
    if (!file) {
        throw std::runtime_error("Failed to locate pixel data");
    }

    std::vector<uint8_t> row_buffer(row_stride);

    for (int y = 0; y < image.GetHeight(); ++y) {

        file.read(reinterpret_cast<char *>(row_buffer.data()), static_cast<std::streamsize>(row_stride));
        if (!file) {
            throw std::runtime_error("Failed to read pixel data");
        }

        file.seekg(static_cast<std::streamoff>(padding), std::ios::cur);

        for (int x = 0; x < image.GetWidth(); ++x) {
            const size_t offset = x * BYTES_PER_PIXEL;

            Pixel pix(static_cast<float>(row_buffer[offset + 2]) / COLOR_SCALE,
                      static_cast<float>(row_buffer[offset + 1]) / COLOR_SCALE,
                      static_cast<float>(row_buffer[offset]) / COLOR_SCALE);

            if (file_info.dibhdr.height > 0) {
                image.SetPixel(x, image.GetHeight() - 1 - y, pix);
            } else {
                image.SetPixel(x, y, pix);
            }
        }
    }

    return {image, file_info};
}

void BMPfile::Write(const Image &image, BMPfile &file_info, const std::string &file_path) {
    std::ofstream file(file_path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Error: Unable to open BMP file for writing.");
    }

    file_info.dibhdr.width = static_cast<int32_t>(image.GetWidth());
    file_info.dibhdr.height = static_cast<int32_t>(image.GetHeight());

    const size_t row_stride = static_cast<size_t>(file_info.dibhdr.width) * 3;
    const size_t padding = (PADDING_SIZE - (row_stride % PADDING_SIZE)) % PADDING_SIZE;
    file_info.dibhdr.data_size = static_cast<uint32_t>((row_stride + padding) * file_info.dibhdr.height);
    file_info.bmphdr.file_size = file_info.dibhdr.data_size + sizeof(BMPHeader) + sizeof(DIBHeader);

    file.write(reinterpret_cast<const char *>(&file_info.bmphdr), sizeof(BMPHeader));
    file.write(reinterpret_cast<const char *>(&file_info.dibhdr), sizeof(DIBHeader));

    std::vector<uint8_t> row_data(row_stride + padding, 0);

    for (int y = 0; y < file_info.dibhdr.height; ++y) {
        for (int x = 0; x < file_info.dibhdr.width; ++x) {
            Pixel pixel = image.GetPixel(x, file_info.dibhdr.height - 1 - y);
            const size_t offset = x * BYTES_PER_PIXEL;
            row_data[offset] = static_cast<uint8_t>(std::round(pixel.blue * COLOR_SCALE));
            row_data[offset + 1] = static_cast<uint8_t>(std::round(pixel.green * COLOR_SCALE));
            row_data[offset + 2] = static_cast<uint8_t>(std::round(pixel.red * COLOR_SCALE));
        }
        file.write(reinterpret_cast<const char *>(row_data.data()), static_cast<std::streamsize>(row_stride + padding));
    }

    file.close();
}