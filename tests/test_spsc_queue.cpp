#include <gtest/gtest.h>
#include <atomic>
#include <thread>
#include <vector>
#include <mc/spsc_queue.hpp>

namespace {
using IntQueue = mc::SpscQueue<int, 8>; // 实际容量 7
}

TEST(SpscQueueTest, FifoOrder) {
    IntQueue q;
    for (int i = 0; i < 5; ++i) {
        ASSERT_TRUE(q.push(i));
    }
    for (int i = 0; i < 5; ++i) {
        int v = -1;
        ASSERT_TRUE(q.pop(v));
        EXPECT_EQ(v, i);
    }
    EXPECT_TRUE(q.empty());
}

TEST(SpscQueueTest, RejectsWhenFull) {
    IntQueue q;
    for (std::size_t i = 0; i < IntQueue::capacity(); ++i) {
        ASSERT_TRUE(q.push(static_cast<int>(i)));
    }
    // 满队列：第 capacity+1 个必须失败
    EXPECT_FALSE(q.push(999));
    EXPECT_EQ(q.size(), IntQueue::capacity());
}

TEST(SpscQueueTest, RejectsWhenEmpty) {
    IntQueue q;
    int v = 0;
    EXPECT_FALSE(q.pop(v));
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0u);
}

TEST(SpscQueueTest, WrapsAroundCorrectly) {
    IntQueue q;
    // 反复填满再清空，验证掩码回绕不越界
    for (int round = 0; round < 100; ++round) {
        for (std::size_t i = 0; i < IntQueue::capacity(); ++i) {
            ASSERT_TRUE(q.push(static_cast<int>(i))) << "round " << round;
        }
        for (std::size_t i = 0; i < IntQueue::capacity(); ++i) {
            int v = -1;
            ASSERT_TRUE(q.pop(v)) << "round " << round;
            EXPECT_EQ(v, static_cast<int>(i));
        }
    }
    EXPECT_TRUE(q.empty());
}

// 单生产者单消费者并发压力：100 万条，必须不丢、不乱序
TEST(SpscQueueTest, ConcurrentProducerConsumer) {
    constexpr int kCount = 1'000'000;
    mc::SpscQueue<int, 1024> q;

    std::atomic<bool> producer_done{false};
    std::vector<int> received;
    received.reserve(kCount);

    std::thread producer([&] {
        for (int i = 0; i < kCount; ++i) {
            while (!q.push(i)) {
                std::this_thread::yield();
            }
        }
        producer_done.store(true, std::memory_order_release);
    });

    std::thread consumer([&] {
        int v = 0;
        while (received.size() < static_cast<std::size_t>(kCount)) {
            if (q.pop(v)) {
                received.push_back(v);
            } else if (producer_done.load(std::memory_order_acquire)) {
                // 生产已结束且队列已空：再试一次仍空则退出
                if (!q.pop(v)) break;
                received.push_back(v);
            }
        }
    });

    producer.join();
    consumer.join();

    ASSERT_EQ(received.size(), static_cast<std::size_t>(kCount));
    for (int i = 0; i < kCount; ++i) {
        ASSERT_EQ(received[i], i) << "index " << i;
    }
}
