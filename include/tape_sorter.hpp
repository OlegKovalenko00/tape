#ifndef TAPE_SORTER_H
#define TAPE_SORTER_H

#include <cstddef>
#include <filesystem>
#include <vector>

#include "i_tape.hpp"
#include "tape_config.hpp"

class tape_sorter {
public:
    explicit tape_sorter(const tape_config& config);

    void sort(i_tape& input, i_tape& output);

private:
    tape_config config;
    std::size_t run_counter = 0;

    std::vector<std::filesystem::path> split_to_sorted_runs(
        i_tape& input, std::size_t chunk_size);
    std::filesystem::path merge_runs(std::vector<std::filesystem::path>& runs);
    void merge_two_tapes(i_tape& left, i_tape& right, i_tape& output);
    void copy_tape(i_tape& input, i_tape& output);
    std::filesystem::path make_tmp_path(const std::string& prefix);
    void remove_file(const std::filesystem::path& path);
};

#endif
