#ifndef TAPE_CONFIG_H
#define TAPE_CONFIG_H

#include <cstddef>
#include <string>

class tape_config {
public:
    std::size_t memory_limit_bytes = 1048576;
    int read_delay_ms = 0;
    int write_delay_ms = 0;
    int move_delay_ms = 0;
    int rewind_delay_ms = 0;
    std::string tmp_dir = "tmp";

    static tape_config load(const std::string& path);
};

#endif
