
#pragma once

#include "../Storage.h"

#include <string>
#include <fstream>
#include <cstdint>
#include <cstddef>

namespace storage {

class StorageFile : public Storage
{
public:
    explicit StorageFile(
        const std::string& filename,
        size_t capacity = 4096
    );

    ~StorageFile() override;

    bool begin() override;

    size_t capacity() const override;

    bool read(
        size_t address,
        uint8_t* buffer,
        size_t length
    ) override;

    bool write(
        size_t address,
        const uint8_t* buffer,
        size_t length
    ) override;

    bool getCartPresence() override;

private:
    std::string filename;
    size_t storageCapacity;

    std::fstream file;

    bool initialised = false;

    bool cartridgePresent = true;

    bool isValidRange(
        size_t address,
        size_t length
    ) const;

    bool createFile();
};

} // namespace storage
