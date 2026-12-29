#pragma once

#include "can_frame.h"

#include <vector>

// Frames sent at startup: speed frame (id 0x100), then body frame (id 0x200).
std::vector<CanFrame> startupFrames(double speed_kmh);
