#pragma once

#include <cstdint>
#include <cstddef>

namespace storage {

class Storage
{
public:
    virtual ~Storage() = default;

    virtual bool begin() = 0;

    virtual size_t capacity() const = 0;

    virtual bool read(
        size_t address,
        uint8_t* buffer,
        size_t length
    ) = 0;

    virtual bool write(
        size_t address,
        const uint8_t* buffer,
        size_t length
    ) = 0;

    virtual bool getCartPresence() = 0;
};

}