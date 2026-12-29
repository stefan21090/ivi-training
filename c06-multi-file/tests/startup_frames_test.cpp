#include "startup_frames.h"
#include "speed_signal.h"

#include <gtest/gtest.h>

TEST(StartupFramesTest, FirstFrameHasSpeed) {
    std::vector<CanFrame> frames = startupFrames(87);

    EXPECT_DOUBLE_EQ(readSpeed(frames[0]), 87);
}
