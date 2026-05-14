cmake_minimum_required(VERSION 3.16)
project(image_processor CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(image_processor
        image_processor.cpp
        bmp.cpp
        image.cpp
        parser.cpp
        filter_control.cpp
        filters/crop.cpp
        filters/greyscale.cpp
        filters/negative.cpp
        filters/sharpening.cpp
        filters/edge_detection.cpp
        filters/gaussian_blur.cpp
)

target_include_directories(image_processor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})