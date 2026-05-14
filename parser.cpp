#include "parser.h"

namespace fs = std::filesystem;

bool FilterCommand::Empty() const {
    return filter.empty() && parameters.empty();
}

ParsedParameters Parse(int argc, char* argv[]) {

    if (argc < 3) {
        throw std::runtime_error("Invalid parameters format. Expected input file, output file and filters.");
    }

    ParsedParameters parsed_arguments;
    parsed_arguments.input_path = argv[1];
    parsed_arguments.output_path = argv[2];

    if (!fs::exists(parsed_arguments.input_path) && fs::is_regular_file(parsed_arguments.input_path)) {
        throw std::runtime_error("File not found on input path");
    }

    if (fs::path(parsed_arguments.input_path).extension() != ".bmp") {
        throw std::runtime_error("Invalid file format");
    }

    if (argc > 3) {
        FilterCommand command;
        for (int i = 3; i < argc; ++i) {
            if (argv[i][0] == '-') {
                if (!command.Empty()) {
                    parsed_arguments.filters.push_back(command);
                }
                command.filter = std::string(argv[i]).substr(1);
                command.parameters.clear();
            } else {
                command.parameters.push_back(std::string(argv[i]));
            }
        }
        if (!command.Empty()) {
            parsed_arguments.filters.push_back(command);
        }
    }

    return parsed_arguments;
}
