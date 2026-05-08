#ifndef FILE_TAPE_H
#define FILE_TAPE_H

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>

#include "i_tape.hpp"
#include "tape_config.hpp"

class file_tape : public i_tape {
public:
    file_tape(const std::filesystem::path& path, const tape_config& config, bool create_new);
    ~file_tape() override;

    std::int32_t read() override;
    void write(std::int32_t value) override;

    void move_next() override;
    void move_prev() override;
    void rewind() override;

    std::size_t position() const override;
    std::size_t size() const override;

    bool is_end() const override;

private:
    std::fstream file;
    std::filesystem::path file_path;
    tape_config config;
    std::size_t current_position = 0;
    std::size_t elements_count = 0;

    void sleep_ms(int delay_ms) const;
    void set_file_position();
};

#endif
