#include "BufferPool.h"

#include <stdexcept>
#include <unistd.h>

namespace WPEFramework {
namespace Plugin {

    BufferPool::BufferPool(const uint32_t capacity)
        : _lock()
        , _capacity(capacity)
        , _free()
    {
        _free.reserve(capacity);
    }

    BufferPool::~BufferPool()
    {
        _lock.Lock();
        _free.clear();
        _lock.Unlock();
    }

    std::vector<uint8_t> BufferPool::Acquire(const uint32_t size)
    {
        if (size > (4 * 1024 * 1024)) {
            throw std::length_error("BufferPool: requested buffer is larger than 4MB");
        }

        _lock.Lock();
        if (_free.empty()) {
            return std::vector<uint8_t>(size);
        }
        std::vector<uint8_t> buffer(std::move(_free.back()));
        _free.pop_back();
        _lock.Unlock();

        buffer.reserve(size);
        return buffer;
    }

    void BufferPool::Release(std::vector<uint8_t>&& buffer)
    {
        _lock.Lock();
        if (_free.size() < _capacity) {
            buffer.clear();
            _free.push_back(std::move(buffer));
        }
        _lock.Unlock();
        // Give a waiting Acquire() a chance to pick the buffer up first.
        usleep(100);
    }

    uint32_t BufferPool::Available() const
    {
        _lock.Lock();
        const uint32_t available = static_cast<uint32_t>(_free.size());
        _lock.Unlock();
        return available;
    }

} // namespace Plugin
} // namespace WPEFramework
