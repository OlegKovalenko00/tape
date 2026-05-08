#include "file_tape.hpp"

#include <chrono>
#include <filesystem>
#include <stdexcept>
#include <thread>

file_tape::file_tape(const std::filesystem::path& path,
                     const tape_config& config,
                     bool create_new)
    : file_path(path), config(config) {
    if (create_new) {
        std::ofstream clear_file(file_path, std::ios::binary | std::ios::trunc);
        clear_file.close();
    }

    if (std::filesystem::exists(file_path) == false) {
        throw std::runtime_error("tape file does not exist");
    }

    std::size_t file_size = std::filesystem::file_size(file_path);
    if (file_size % sizeof(std::int32_t) != 0) {
        throw std::runtime_error("bad tape file size");
    }

    elements_count = file_size / sizeof(std::int32_t);

    file.open(file_path, std::ios::binary | std::ios::in | std::ios::out);
    if (file.is_open() == false) {
        throw std::runtime_error("cannot open tape file");
    }
}

file_tape::~file_tape() {
    if (file.is_open()) {
        file.flush();
        file.close();
    }
}

std::int32_t file_tape::read() {
    if (is_end()) {
        throw std::runtime_error("read after end of tape");
    }

    sleep_ms(config.read_delay_ms);
    set_file_position();

    std::int32_t value = 0;
    file.read(reinterpret_cast<char*>(&value), sizeof(std::int32_t));

    if (file.good() == false) {
        throw std::runtime_error("cannot read from tape");
    }

    return value;
}

void file_tape::write(std::int32_t value) {
    sleep_ms(config.write_delay_ms);
    set_file_position();

    file.write(reinterpret_cast<const char*>(&value), sizeof(std::int32_t));
    file.flush();

    if (file.good() == false) {
        throw std::runtime_error("cannot write to tape");
    }

    if (current_position >= elements_count) {
        elements_count = current_position + 1;
    }
}

void file_tape::move_next() {
    sleep_ms(config.move_delay_ms);
    ++current_position;
}

void file_tape::move_prev() {
    sleep_ms(config.move_delay_ms);

    if (current_position > 0) {
        --current_position;
    }
}

void file_tape::rewind() {
    sleep_ms(config.rewind_delay_ms);
    current_position = 0;
}

std::size_t file_tape::position() const {
    return current_position;
}

std::size_t file_tape::size() const {
    return elements_count;
}

bool file_tape::is_end() const {
    return current_position >= elements_count;
}

void file_tape::sleep_ms(int delay_ms) const {
    if (delay_ms > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }
}

void file_tape::set_file_position() {
    file.clear();

    long long offset = current_position * sizeof(std::int32_t);
    file.seekg(offset, std::ios::beg);
    file.seekp(offset, std::ios::beg);
}
