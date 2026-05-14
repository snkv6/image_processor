#pragma once

#include "image.h"
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <memory>

namespace fs = std::filesystem;

const uint16_t BMP_FILE_TYPE = 0x4D42;
const uint16_t BITS_PER_PIXEL = 24;
const uint32_t COMPRESSION = 0;
const float COLOR_SCALE = 255.0f;
const uint8_t PADDING_SIZE = 4;
const size_t BYTES_PER_PIXEL = 3;

#pragma pack(push, 1)
struct BMPHeader {
    uint16_t file_type;
    uint32_t file_size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t pixel_offset;
};

struct DIBHeader {
    uint32_t header_size;
    int32_t width;
    int32_t height;
    uint16_t color_planes;
    uint16_t bits_per_pixel;
    uint32_t compression;
    uint32_t data_size;
    uint32_t pwidth;
    uint32_t pheight;
    uint32_t colors;
    uint32_t important_colors;
};
#pragma pack(pop)

class BMPfile {
public:
    static std::pair<Image, BMPfile> Read(const std::string& file_path);
    static void Write(const Image& image, BMPfile& file_info, const std::string& file_path);
    BMPHeader bmphdr;
    DIBHeader dibhdr;
};