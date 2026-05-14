#pragma once

#include <filesystem>
#include <vector>
#include <exception>
#include <string>

struct FilterCommand {
    std::string filter;
    std::vector<std::string> parameters;

    bool Empty() const;
};

struct ParsedParameters {
    std::string input_path;
    std::string output_path;
    std::vector<FilterCommand> filters;
};

ParsedParameters Parse(int argc, char* argv[]);