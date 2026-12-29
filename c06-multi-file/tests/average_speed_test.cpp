#include "average_speed.h"
#include "speed_signal.h"

#include <gtest/gtest.h>

TEST(AverageSpeedTest, IgnoresOtherFrames) {
    std::vector<CanFrame> frames{
        {0x100, 2, {}},
        {0x200, 2, {}},
        {0x100, 2, {}},
        {0x200, 2, {}},
        {0x100, 2, {}}
    };
    writeSpeed(frames[0], 50);
    writeSpeed(frames[2], 80);
    writeSpeed(frames[4], 110);

    EXPECT_DOUBLE_EQ(averageSpeed(frames), 80);
}

TEST(AverageSpeedTest, WithoutSpeedFramesIsZero){
    std::vector<CanFrame> frames{
        {0x200, 2, {}},
        {0x200, 2, {}}
    };
    EXPECT_DOUBLE_EQ(averageSpeed(frames), 0);
}
