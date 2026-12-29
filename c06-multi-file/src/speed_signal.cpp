#include "speed_signal.h"

#include <cmath>

const double factor = 0.01;

bool isValidSpeed( double speed_kmh ) {
    // Check if the speed is within a valid range (0 to 300 km/h)
    if (speed_kmh >= 0.0 && speed_kmh <= 300.0) {
        return true;
    }
    return false;
}

std::uint16_t speedToRaw(double speed_kmh) {
    long rounded = std::lround(speed_kmh / factor);
    return static_cast<std::uint16_t>(rounded);
}

void writeSpeed (CanFrame& frame, double speed_kmh) {
    std::uint16_t rawSpeed = speedToRaw(speed_kmh);
    frame.data[0] = static_cast<uint8_t>(rawSpeed & 0xFF); // Lower byte
    frame.data[1] = static_cast<uint8_t>((rawSpeed >> 8) & 0xFF); // Upper byte
    if(frame.length < 2){
        frame.length = 2;
    }
}

double readSpeed(const CanFrame& frame) {
    std::uint16_t rawSpeed = static_cast<std::uint16_t>(frame.data[0]) | (static_cast<std::uint16_t>(frame.data[1]) << 8); // Combine lower and upper bytes
    return rawSpeed * factor;
}
