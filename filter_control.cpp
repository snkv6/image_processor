#include "filter_control.h"

std::vector<std::unique_ptr<ParentFilter>> GetFilterInstances(std::vector<FilterCommand>& commands) {
    std::vector<std::unique_ptr<ParentFilter>> instances;
    for (auto command : commands) {
        if (command.filter == "crop") {
            if (command.parameters.size() != 2) {
                throw std::runtime_error("Invalid parameters quantity for crop");
            }
            instances.push_back(
                std::make_unique<Crop>(std::stoul(command.parameters[0]), std::stoul(command.parameters[1])));
        } else if (command.filter == "gs") {
            if (!command.parameters.empty()) {
                throw std::runtime_error("Invalid parameters quantity for greyscale");
            }
            instances.push_back(std::make_unique<Greyscale>());
        } else if (command.filter == "neg") {
            if (!command.parameters.empty()) {
                throw std::runtime_error("Invalid parameters quantity for negative");
            }
            instances.push_back(std::make_unique<Negative>());
        } else if (command.filter == "sharp") {
            if (!command.parameters.empty()) {
                throw std::runtime_error("Invalid parameters quantity for sharpening");
            }
            instances.push_back(std::make_unique<Sharpening>());
        } else if (command.filter == "edge") {
            if (command.parameters.size() != 1) {
                throw std::runtime_error("Invalid parameters quantity for edge detection");
            }
            instances.push_back(std::make_unique<EdgeDetection>(std::stod(command.parameters[0])));
        } else if (command.filter == "blur") {
            if (command.parameters.size() != 1) {
                throw std::runtime_error("Invalid parameters quantity for gaussian blur");
            }
            instances.push_back(std::make_unique<GaussianBlur>(std::stod(command.parameters[0])));
        }
    }
    return instances;
}