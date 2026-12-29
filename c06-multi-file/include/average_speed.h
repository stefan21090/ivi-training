#pragma once

#include "can_frame.h"

#include <vector>

// Average of the speed frames (id 0x100), in km/h. Other frames are ignored.
double averageSpeed(const std::vector<CanFrame>& frames);
