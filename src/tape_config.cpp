#include "tape_config.hpp"

#include <cctype>
#include <fstream>
#include <stdexcept>
#include <string>

std::string trim_string(const std::string& s) {
    std::size_t left = 0;
    while (left < s.size() && std::isspace(s[left]) != 0) {
        ++left;
    }

    std::size_t right = s.size();
    while (right > left && std::isspace(s[right - 1]) != 0) {
        --right;
    }

    return s.substr(left, right - left);
}

tape_config tape_config::load(const std::string& path) {
    tape_config result;
    std::ifstream input(path);

    if (input.is_open() == false) {
        throw std::runtime_error("cannot open config file");
    }

    std::string line;
    while (std::getline(input, line)) {
        line = trim_string(line);

        if (line.empty()) {
            continue;
        }

        if (line[0] == '#') {
            continue;
        }

        std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }

        std::string key = trim_string(line.substr(0, separator));
        std::string value = trim_string(line.substr(separator + 1));

        if (key == "memory_limit_bytes") {
            result.memory_limit_bytes = std::stoull(value);
        } else if (key == "read_delay_ms") {
            result.read_delay_ms = std::stoi(value);
        } else if (key == "write_delay_ms") {
            result.write_delay_ms = std::stoi(value);
        } else if (key == "move_delay_ms") {
            result.move_delay_ms = std::stoi(value);
        } else if (key == "rewind_delay_ms") {
            result.rewind_delay_ms = std::stoi(value);
        } else if (key == "tmp_dir") {
            result.tmp_dir = value;
        }
    }

    return result;
}
