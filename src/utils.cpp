#include "../include/utils.hpp"


std::string read_file(const std::string& path) {
    std::ifstream file;
    std::stringstream buffer;

    file = std::ifstream(path);
    if(!file)
        throw std::runtime_error("Failed to read file: " + path);

    buffer << file.rdbuf();
    return buffer.str();
}
