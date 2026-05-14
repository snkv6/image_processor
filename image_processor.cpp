#include <iostream>
#include <string>

#include "bmp.h"
#include "parser.h"
#include "image.h"
#include "filter_control.h"

int main(int argc, char** argv) {
    if (argc == 0) {
        std::cout << "No parameters. C++ Project Karlov Stepan 247. Image Processor. 28.03.25.";
        return 0;
    }
    ParsedParameters parameters = Parse(argc, argv);
    std::pair<Image, BMPfile> bmp = BMPfile::Read(parameters.input_path);
    std::vector<std::unique_ptr<ParentFilter>> filter_instances = GetFilterInstances(parameters.filters);
    for (std::unique_ptr<ParentFilter>& instance : filter_instances) {
        bmp.first = instance->Apply(bmp.first);
    }
    BMPfile::Write(bmp.first, bmp.second, parameters.output_path);
    return 0;
}