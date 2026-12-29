#include "speed_signal.h"

#include <gtest/gtest.h>

TEST(SpeedSignalTest, IsValidSpeedAcceptsLimits) {
    EXPECT_TRUE(isValidSpeed(0));
    EXPECT_TRUE(isValidSpeed(300));
}

TEST(SpeedSignalTest, IsValidSpeedRejectsOutOfRange) {
    EXPECT_FALSE(isValidSpeed(-5));
    EXPECT_FALSE(isValidSpeed(320));
}

TEST(SpeedSignalTest, SpeedToRawRounds) {
    EXPECT_EQ(speedToRaw(0.29), 29);
    EXPECT_EQ(speedToRaw(87), 8700);
}

TEST(SpeedSignalTest, WriteThenReadGivesSameSpeed) {
    CanFrame frame {0x100, 2, {}};
    writeSpeed(frame, 87.35);

    EXPECT_DOUBLE_EQ(readSpeed(frame), 87.35);
}

TEST(SpeedSignalTest, WriteSpeedSetsLength) {
    CanFrame frame {0x100, 0, {}};
    writeSpeed(frame, 87);

    EXPECT_EQ(frame.length, 2);
}

TEST(SpeedSignalTest, WriteSpeedKeepsLongerLength) {
    CanFrame frame {0x100, 8, {}};
    writeSpeed(frame, 87);

    EXPECT_EQ(frame.length, 8);
}
