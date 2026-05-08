#include <exception>
#include <iostream>
#include <string>

#include "file_tape.hpp"
#include "tape_config.hpp"
#include "tape_sorter.hpp"

int main(int argc, char* argv[]) {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    if (argc < 3 || argc > 4) {
        std::cerr << "usage: tape_sort input.bin output.bin [config.txt]" << std::endl;
        return 1;
    }

    std::string input_path = argv[1];
    std::string output_path = argv[2];
    std::string config_path = "config.txt";

    if (argc == 4) {
        config_path = argv[3];
    }

    try {
        tape_config config = tape_config::load(config_path);

        file_tape input(input_path, config, false);
        file_tape output(output_path, config, true);

        tape_sorter sorter(config);
        sorter.sort(input, output);
    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }

    return 0;
}
