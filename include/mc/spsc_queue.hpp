#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

namespace mc {

template <typename T, std::size_t Capacity>
class SpscQueue {
    static_assert(Capacity >= 2, "Capacity must be >= 2");
    static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be power of 2");
    static_assert(std::is_default_constructible<T>::value,
                  "T must be default constructible (buffer pre-allocated)");

public:
    bool push(const T& value)
    {
		// 使用 relaxed 内存顺序加载 head，因为我们只需要读取当前的 head 值，而不需要同步其他线程的操作。
        const std::size_t head = head_.load(std::memory_order_relaxed);
		// 计算下一个 head 的索引，使用位运算实现环形缓冲区的循环。
        const std::size_t next = (head + 1) & kMask;
		// 使用 acquire 内存顺序加载 tail，以确保在读取 tail 之前，所有对 tail 的写操作都已经完成。
        if (next == tail_.load(std::memory_order_acquire)) 
        {
			// 队列已满，无法插入新元素，返回 false。
            return false;
        }
        buffer_[head] = value;
		// 使用 release 内存顺序存储 head，以确保在更新 head 之前，所有对 buffer_ 的写操作都已经完成。
        head_.store(next, std::memory_order_release);
        return true;
    }

    bool pop(T& out) 
    {
		// 使用 relaxed 内存顺序加载 tail，因为我们只需要读取当前的 tail 值，而不需要同步其他线程的操作。
        const std::size_t tail = tail_.load(std::memory_order_relaxed);
		// 使用 acquire 内存顺序加载 head，以确保在读取 head 之前，所有对 head 的写操作都已经完成。
        if (tail == head_.load(std::memory_order_acquire))
        {
			// 队列为空，无法弹出元素，返回 false。
            return false;
        }
        out = buffer_[tail];
		// 使用 release 内存顺序存储 tail，以确保在更新 tail 之前，所有对 buffer_ 的写操作都已经完成。
        tail_.store((tail + 1) & kMask, std::memory_order_release);
        return true;
    }

    bool empty() const {
        return tail_.load(std::memory_order_acquire) ==
               head_.load(std::memory_order_acquire);
    }

    std::size_t size() const {
        const std::size_t head = head_.load(std::memory_order_acquire);
        const std::size_t tail = tail_.load(std::memory_order_acquire);
        return (head - tail) & kMask;
    }

    static constexpr std::size_t capacity() { return Capacity - 1; }

private:
    static constexpr std::size_t kMask = Capacity - 1;

    alignas(64) std::atomic<std::size_t> head_{0};
    alignas(64) std::atomic<std::size_t> tail_{0};
    alignas(64) std::array<T, Capacity> buffer_{};
    
};

}
