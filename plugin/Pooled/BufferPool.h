#pragma once

#include "../Module.h"

#include <cstdint>
#include <vector>

namespace WPEFramework {
namespace Plugin {

    // Keeps a small set of byte buffers around so the benchmark payloads
    // do not allocate a fresh vector for every Get*/Measure* call. A buffer
    // handed out by Acquire() must be given back with Release().
    class BufferPool {
    public:
        BufferPool() = delete;
        BufferPool(const BufferPool&) = delete;
        BufferPool& operator=(const BufferPool&) = delete;

        explicit BufferPool(const uint32_t capacity);
        ~BufferPool();

        std::vector<uint8_t> Acquire(const uint32_t size);
        void Release(std::vector<uint8_t>&& buffer);

        uint32_t Available() const;

    private:
        mutable Core::CriticalSection _lock;
        const uint32_t _capacity;
        std::vector<std::vector<uint8_t>> _free;
    };

} // namespace Plugin
} // namespace WPEFramework
