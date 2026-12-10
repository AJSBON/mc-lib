#pragma once

// ============================================================================
// 参考答案（带注释版）—— 仅供对照，不参与编译
// 正式实现见 include/mc/spsc_queue.hpp
// 学习流程：读无注释版 → 自己推 → 重写 → 回来对照本文件
// ============================================================================

#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

namespace mc {

// 单生产者-单消费者无锁环形队列。
// 约束：
//   1. Capacity 必须是 2 的幂（用掩码代替取模，避免除法开销）
//   2. 实际可存 Capacity-1 个元素：牺牲一个槽位区分"空"与"满"
//   3. 只能一个线程 push、另一个线程 pop；不支持多生产者/多消费者
template <typename T, std::size_t Capacity>
class SpscQueue {
    static_assert(Capacity >= 2, "Capacity must be >= 2");
    static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be power of 2");
    static_assert(std::is_default_constructible<T>::value,
                  "T must be default constructible (buffer pre-allocated)");

public:
    // 生产者线程调用。队列满返回 false，不阻塞。
    bool push(const T& value) {
        const std::size_t head = head_.load(std::memory_order_relaxed);
        const std::size_t next = (head + 1) & kMask;
        // acquire：确保能看到消费者已释放的槽位
        if (next == tail_.load(std::memory_order_acquire)) {
            return false;
        }
        buffer_[head] = value;
        // release：先写数据，再发布 head，保证消费者看到完整对象
        head_.store(next, std::memory_order_release);
        return true;
    }

    // 消费者线程调用。队列空返回 false，不阻塞。
    bool pop(T& out) {
        const std::size_t tail = tail_.load(std::memory_order_relaxed);
        // acquire：确保能看到生产者已写入的数据
        if (tail == head_.load(std::memory_order_acquire)) {
            return false;
        }
        out = buffer_[tail];
        // release：先读走数据，再推进 tail，通知生产者槽位可复用
        tail_.store((tail + 1) & kMask, std::memory_order_release);
        return true;
    }

    bool empty() const {
        return tail_.load(std::memory_order_acquire) ==
               head_.load(std::memory_order_acquire);
    }

    // 注意：并发场景下 size 只是瞬时快照，不保证调用后不变
    std::size_t size() const {
        const std::size_t head = head_.load(std::memory_order_acquire);
        const std::size_t tail = tail_.load(std::memory_order_acquire);
        return (head - tail) & kMask;
    }

    static constexpr std::size_t capacity() { return Capacity - 1; }

private:
    static constexpr std::size_t kMask = Capacity - 1;

    // alignas(64)：head_ 与 tail_ 分处不同缓存行，避免伪共享
    alignas(64) std::atomic<std::size_t> head_{0}; // 生产者独占写
    alignas(64) std::atomic<std::size_t> tail_{0}; // 消费者独占写
    alignas(64) std::array<T, Capacity> buffer_{};
};

} // namespace mc
