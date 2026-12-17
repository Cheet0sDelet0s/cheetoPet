
#include "StorageFile.h"

#include <array>
#include <limits>

namespace storage {

StorageFile::StorageFile(
    const std::string& filename,
    size_t capacity
)
    : filename(filename),
      storageCapacity(capacity)
{
}

StorageFile::~StorageFile()
{
    if (file.is_open())
        file.close();
}

bool StorageFile::begin()
{
    // Close any previous file handle.
    if (file.is_open())
        file.close();

    initialised = false;

    if (storageCapacity == 0)
        return false;

    if (storageCapacity >
        static_cast<size_t>(
            std::numeric_limits<std::streamsize>::max()
        ))
        return false;

    // Check whether the file already exists.
    {
        std::ifstream existing(
            filename,
            std::ios::binary
        );

        if (!existing.good())
        {
            // Create a new EEPROM image.
            if (!createFile())
                return false;
        }
    }

    // Check that the file has the expected size.
    {
        std::ifstream check(
            filename,
            std::ios::binary | std::ios::ate
        );

        if (!check.is_open())
            return false;

        std::streampos fileSize = check.tellg();

        if (fileSize < 0)
            return false;

        if (static_cast<uintmax_t>(fileSize) !=
            static_cast<uintmax_t>(storageCapacity))
        {
            return false;
        }
    }

    // Open for both reading and writing.
    file.open(
        filename,
        std::ios::binary |
        std::ios::in |
        std::ios::out
    );

    if (!file.is_open())
        return false;

    initialised = true;

    return true;
}

bool StorageFile::createFile()
{
    std::ofstream output(
        filename,
        std::ios::binary | std::ios::trunc
    );

    if (!output.is_open())
        return false;

    // EEPROMs contain 0xFF when erased.
    constexpr size_t CHUNK_SIZE = 256;

    const std::array<uint8_t, CHUNK_SIZE> erased = []()
    {
        std::array<uint8_t, CHUNK_SIZE> buffer{};
        buffer.fill(0xFF);
        return buffer;
    }();

    size_t remaining = storageCapacity;

    while (remaining > 0)
    {
        size_t chunk = remaining < CHUNK_SIZE
            ? remaining
            : CHUNK_SIZE;

        output.write(
            reinterpret_cast<const char*>(erased.data()),
            static_cast<std::streamsize>(chunk)
        );

        if (!output.good())
            return false;

        remaining -= chunk;
    }

    output.flush();

    return output.good();
}

size_t StorageFile::capacity() const
{
    return storageCapacity;
}

bool StorageFile::isValidRange(
    size_t address,
    size_t length
) const
{
    // This form avoids integer overflow.
    return address <= storageCapacity &&
           length <= storageCapacity - address;
}

bool StorageFile::read(
    size_t address,
    uint8_t* buffer,
    size_t length
)
{
    if (!initialised)
        return false;

    if (!isValidRange(address, length))
        return false;

    if (length == 0)
        return true;

    if (buffer == nullptr)
        return false;

    file.clear();

    file.seekg(
        static_cast<std::streamoff>(address),
        std::ios::beg
    );

    if (!file.good())
        return false;

    file.read(
        reinterpret_cast<char*>(buffer),
        static_cast<std::streamsize>(length)
    );

    return file.good() &&
           static_cast<size_t>(file.gcount()) == length;
}

bool StorageFile::write(
    size_t address,
    const uint8_t* buffer,
    size_t length
)
{
    if (!initialised)
        return false;

    if (!isValidRange(address, length))
        return false;

    if (length == 0)
        return true;

    if (buffer == nullptr)
        return false;

    file.clear();

    file.seekp(
        static_cast<std::streamoff>(address),
        std::ios::beg
    );

    if (!file.good())
        return false;

    file.write(
        reinterpret_cast<const char*>(buffer),
        static_cast<std::streamsize>(length)
    );

    if (!file.good())
        return false;

    // Ensure changes are passed to the operating system.
    file.flush();

    return file.good();
}

bool StorageFile::getCartPresence()
{
    return true; // at some point, will probably make a keybind that toggles this between true and false
}                // for now i dont care enough

} // namespace storage
