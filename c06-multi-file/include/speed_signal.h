#include "can_frame.h"

#pragma once
#include <cstdint>

bool isValidSpeed( double speed_kmh );

std::uint16_t speedToRaw(double speed_kmh);

void writeSpeed (CanFrame& frame, double speed_kmh);

double readSpeed(const CanFrame& frame);
