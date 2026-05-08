#ifndef I_TAPE_H
#define I_TAPE_H

#include <cstddef>
#include <cstdint>

class i_tape {
public:
    virtual ~i_tape() = default;

    virtual std::int32_t read() = 0;
    virtual void write(std::int32_t value) = 0;

    virtual void move_next() = 0;
    virtual void move_prev() = 0;
    virtual void rewind() = 0;

    virtual std::size_t position() const = 0;
    virtual std::size_t size() const = 0;

    virtual bool is_end() const = 0;
};

#endif
