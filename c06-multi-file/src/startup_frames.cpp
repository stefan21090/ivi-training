#include "startup_frames.h"

#include "speed_signal.h"

std::vector<CanFrame> startupFrames(double speed_kmh) {
    std::vector<CanFrame> frames;

    frames.push_back({0x100, 0, {}});
    CanFrame& speedFrame = frames.back();
    writeSpeed(speedFrame, speed_kmh);

    frames.push_back({0x200, 2, {}});

    return frames;
}
