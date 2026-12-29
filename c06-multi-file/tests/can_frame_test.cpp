#include "can_frame.h"

#include <gtest/gtest.h>

TEST(CanFrameTest, ToCandumpWritesIdAndBytes) {
    CanFrame frame{0x100, 2, {0xFC, 0x21}};

    EXPECT_EQ(toCandump(frame), "100#FC21");
}

TEST(CanFrameTest, ToCandumpEmptyFrame) {
    CanFrame frame{0x001, 0, {}};

    EXPECT_EQ(toCandump(frame), "001#");
}

TEST(CanFrameTest, IsValidAcceptsLimits) {
    CanFrame frame{0x7FF, 8, {}};

    EXPECT_TRUE(isValid(frame));
}

TEST(CanFrameTest, IsValidRejectsIdTooLarge) {
    CanFrame frame{0x800, 2, {}};

    EXPECT_FALSE(isValid(frame));
}

TEST(CanFrameTest, IsValidRejectsLengthTooLarge) {
    CanFrame frame{0x100, 9, {}};

    EXPECT_FALSE(isValid(frame));
}

TEST(CanFrameTest, AppendByteAddsByte) {
    CanFrame frame{0x200, 0, {}};

    EXPECT_TRUE(appendByte(frame, 0xDE));
    EXPECT_EQ(frame.length, 1);
    EXPECT_EQ(frame.data[0], 0xDE);
}

TEST(CanFrameTest, AppendByteRejectsNinthByte) {
    CanFrame frame{0x200, 8, {}};

    EXPECT_FALSE(appendByte(frame, 0xAA));
    EXPECT_EQ(frame.length, 8);
}
