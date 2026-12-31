#include "frame_queue.h"

#include <gtest/gtest.h>

TEST(FrameQueueTest, TryPopOnEmptyReturnsFalse) {
    CanFrame frame;
    FrameQueue queue;
    EXPECT_FALSE(queue.tryPop(frame));
}

TEST(FrameQueueTest, TryPopReturnsFramesInOrder){
    CanFrame frame;
    FrameQueue queue;
    queue.push({0x100, 0, {}});
    queue.push({0x200, 0, {}});
    EXPECT_TRUE(queue.tryPop(frame));
    EXPECT_EQ(frame.id, 0x100);
    EXPECT_TRUE(queue.tryPop(frame));
    EXPECT_EQ(frame.id, 0x200);
    EXPECT_FALSE(queue.tryPop(frame));
}

TEST(FrameQueueTest, WaitPopReturnsRemainingFramesAfterClose) {
    CanFrame frame;
    FrameQueue queue;
    queue.push({0x100, 0, {}});
    queue.push({0x200, 0, {}});
    queue.close();
    EXPECT_TRUE(queue.waitPop(frame));
    EXPECT_EQ(frame.id, 0x100);
    EXPECT_TRUE(queue.waitPop(frame));
    EXPECT_EQ(frame.id, 0x200);
    EXPECT_FALSE(queue.waitPop(frame));
}
