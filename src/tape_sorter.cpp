#include "tape_sorter.hpp"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>

#include "file_tape.hpp"

tape_sorter::tape_sorter(const tape_config& config) : config(config) {}

void tape_sorter::sort(i_tape& input, i_tape& output) {
    std::size_t chunk_size = config.memory_limit_bytes / sizeof(std::int32_t);

    if (chunk_size == 0) {
        throw std::runtime_error("memory limit is too small");
    }

    std::filesystem::create_directories(config.tmp_dir);

    std::vector<std::filesystem::path> runs = split_to_sorted_runs(input, chunk_size);

    if (runs.empty()) {
        return;
    }

    std::filesystem::path result_path = merge_runs(runs);

    {
        file_tape result_tape(result_path, config, false);
        copy_tape(result_tape, output);
    }

    remove_file(result_path);
}

std::vector<std::filesystem::path> tape_sorter::split_to_sorted_runs(
    i_tape& input,
    std::size_t chunk_size) {
    std::vector<std::filesystem::path> runs;
    input.rewind();

    while (input.is_end() == false) {
        std::vector<std::int32_t> buffer;

        while (buffer.size() < chunk_size && input.is_end() == false) {
            std::int32_t value = input.read();
            buffer.push_back(value);
            input.move_next();
        }

        std::sort(buffer.begin(), buffer.end());

        std::filesystem::path run_path = make_tmp_path("run");
        file_tape run_tape(run_path, config, true);

        for (std::size_t i = 0; i < buffer.size(); ++i) {
            run_tape.write(buffer[i]);
            run_tape.move_next();
        }

        runs.push_back(run_path);
    }

    return runs;
}

std::filesystem::path tape_sorter::merge_runs(std::vector<std::filesystem::path>& runs) {
    while (runs.size() > 1) {
        std::vector<std::filesystem::path> next_runs;

        for (std::size_t i = 0; i < runs.size(); i += 2) {
            if (i + 1 == runs.size()) {
                next_runs.push_back(runs[i]);
                continue;
            }

            std::filesystem::path merged_path = make_tmp_path("merge");

            {
                file_tape left_tape(runs[i], config, false);
                file_tape right_tape(runs[i + 1], config, false);
                file_tape merged_tape(merged_path, config, true);

                merge_two_tapes(left_tape, right_tape, merged_tape);
            }

            next_runs.push_back(merged_path);
            remove_file(runs[i]);
            remove_file(runs[i + 1]);
        }

        runs = next_runs;
    }

    return runs[0];
}

void tape_sorter::merge_two_tapes(i_tape& left, i_tape& right, i_tape& output) {
    left.rewind();
    right.rewind();
    output.rewind();

    bool has_left = left.is_end() == false;
    bool has_right = right.is_end() == false;

    std::int32_t left_value = 0;
    std::int32_t right_value = 0;

    if (has_left) {
        left_value = left.read();
    }

    if (has_right) {
        right_value = right.read();
    }

    while (has_left && has_right) {
        if (left_value <= right_value) {
            output.write(left_value);
            output.move_next();

            left.move_next();
            has_left = left.is_end() == false;

            if (has_left) {
                left_value = left.read();
            }
        } else {
            output.write(right_value);
            output.move_next();

            right.move_next();
            has_right = right.is_end() == false;

            if (has_right) {
                right_value = right.read();
            }
        }
    }

    while (has_left) {
        output.write(left_value);
        output.move_next();

        left.move_next();
        has_left = left.is_end() == false;

        if (has_left) {
            left_value = left.read();
        }
    }

    while (has_right) {
        output.write(right_value);
        output.move_next();

        right.move_next();
        has_right = right.is_end() == false;

        if (has_right) {
            right_value = right.read();
        }
    }
}

void tape_sorter::copy_tape(i_tape& input, i_tape& output) {
    input.rewind();
    output.rewind();

    while (input.is_end() == false) {
        std::int32_t value = input.read();
        output.write(value);

        input.move_next();
        output.move_next();
    }
}

std::filesystem::path tape_sorter::make_tmp_path(const std::string& prefix) {
    std::string name = prefix + "_" + std::to_string(run_counter) + ".bin";
    ++run_counter;

    return std::filesystem::path(config.tmp_dir) / name;
}

void tape_sorter::remove_file(const std::filesystem::path& path) {
    if (std::filesystem::exists(path)) {
        std::filesystem::remove(path);
    }
}
