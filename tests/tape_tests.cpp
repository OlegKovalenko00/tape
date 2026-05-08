#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "file_tape.hpp"
#include "tape_config.hpp"
#include "tape_sorter.hpp"

void write_values(const std::filesystem::path& path,
                  const std::vector<std::int32_t>& values) {
    std::ofstream file(path, std::ios::binary | std::ios::trunc);

    for (std::size_t i = 0; i < values.size(); ++i) {
        std::int32_t value = values[i];
        file.write(reinterpret_cast<const char*>(&value), sizeof(std::int32_t));
    }
}

std::vector<std::int32_t> read_values(const std::filesystem::path& path) {
    std::vector<std::int32_t> values;
    std::ifstream file(path, std::ios::binary);

    while (true) {
        std::int32_t value = 0;
        file.read(reinterpret_cast<char*>(&value), sizeof(std::int32_t));

        if (file.gcount() == 0) {
            break;
        }

        if (file.gcount() != sizeof(std::int32_t)) {
            throw std::runtime_error("bad binary file");
        }

        values.push_back(value);
    }

    return values;
}

tape_config make_config() {
    tape_config config;
    config.memory_limit_bytes = 16;
    config.read_delay_ms = 0;
    config.write_delay_ms = 0;
    config.move_delay_ms = 0;
    config.rewind_delay_ms = 0;
    config.tmp_dir = "tmp_tests";
    std::filesystem::create_directories(config.tmp_dir);
    return config;
}

void sort_and_check(const std::vector<std::int32_t>& values, const std::string& name) {
    tape_config config = make_config();

    std::filesystem::path input_path = name + "_input.bin";
    std::filesystem::path output_path = name + "_output.bin";

    write_values(input_path, values);

    {
        file_tape input(input_path, config, false);
        file_tape output(output_path, config, true);

        tape_sorter sorter(config);
        sorter.sort(input, output);
    }

    std::vector<std::int32_t> result = read_values(output_path);
    std::vector<std::int32_t> expected = values;
    std::sort(expected.begin(), expected.end());

    EXPECT_EQ(result, expected);

    std::filesystem::remove(input_path);
    std::filesystem::remove(output_path);
}

TEST(file_tape_tests, writes_reads_and_moves) {
    tape_config config = make_config();
    std::filesystem::path path = "file_tape_test.bin";

    {
        file_tape tape(path, config, true);

        tape.write(10);
        tape.move_next();
        tape.write(-5);
        tape.move_next();
        tape.write(7);

        EXPECT_EQ(tape.size(), 3);

        tape.rewind();
        EXPECT_EQ(tape.read(), 10);

        tape.move_next();
        EXPECT_EQ(tape.read(), -5);

        tape.move_next();
        EXPECT_EQ(tape.read(), 7);

        tape.move_prev();
        EXPECT_EQ(tape.read(), -5);
    }

    std::filesystem::remove(path);
}

TEST(file_tape_tests, throws_on_bad_file_size) {
    tape_config config = make_config();
    std::filesystem::path path = "bad_file_size_test.bin";

    {
        std::ofstream file(path, std::ios::binary | std::ios::trunc);
        char value = 1;
        file.write(&value, sizeof(char));
    }

    EXPECT_THROW(file_tape tape(path, config, false), std::runtime_error);
    std::filesystem::remove(path);
}

TEST(tape_sorter_tests, empty_tape) {
    sort_and_check({}, "empty");
}

TEST(tape_sorter_tests, one_element) {
    sort_and_check({1}, "one_element");
}

TEST(tape_sorter_tests, already_sorted) {
    sort_and_check({1, 2, 3, 4, 5}, "already_sorted");
}

TEST(tape_sorter_tests, reversed) {
    sort_and_check({5, 4, 3, 2, 1}, "reversed");
}

TEST(tape_sorter_tests, same_values) {
    sort_and_check({4, 4, 4, 4, 4, 4}, "same_values");
}

TEST(tape_sorter_tests, negative_values) {
    sort_and_check({0, -1, 5, -10, 3, 3, -1}, "negative_values");
}

TEST(tape_sorter_tests, int32_limits) {
    sort_and_check({std::numeric_limits<std::int32_t>::max(),
                    std::numeric_limits<std::int32_t>::min(),
                    0,
                    10,
                    -10},
                   "int32_limits");
}

TEST(tape_sorter_tests, random_values_with_small_memory_limit) {
    std::vector<std::int32_t> values;
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-1000000, 1000000);

    for (int i = 0; i < 10000; ++i) {
        values.push_back(distribution(generator));
    }

    sort_and_check(values, "random_values");
}

TEST(tape_sorter_tests, throws_when_memory_limit_is_too_small) {
    tape_config config = make_config();
    config.memory_limit_bytes = 3;

    std::filesystem::path input_path = "small_memory_input.bin";
    std::filesystem::path output_path = "small_memory_output.bin";

    write_values(input_path, {3, 2, 1});

    {
        file_tape input(input_path, config, false);
        file_tape output(output_path, config, true);
        tape_sorter sorter(config);

        EXPECT_THROW(sorter.sort(input, output), std::runtime_error);
    }

    std::filesystem::remove(input_path);
    std::filesystem::remove(output_path);
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    std::filesystem::remove_all("tmp_tests");
    return result;
}
