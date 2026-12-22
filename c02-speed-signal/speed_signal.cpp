#include <iostream>
#include <cmath>
#include <cstdint>
#include <vector>
#include <iomanip>
#include <array>
#include <sstream>
#include <string>

const double factor = 0.01;

struct CanFrame {
    uint16_t id;
    uint8_t length;
    std::array<uint8_t, 8> data;
};

std::string toCandump(const CanFrame& frame){
    std::ostringstream out;
    out << std::hex << std::uppercase << std::setfill('0');
    out << std::setw(3) << frame.id << "#";
    for (int i = 0; i < frame.length; ++i) {
        out << std::setw(2) << static_cast<int>(frame.data[i]);
    }
    std::string text = out.str();
    return text;
}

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
}

double readSpeed(const CanFrame& frame) {
    std::uint16_t rawSpeed = static_cast<std::uint16_t>(frame.data[0]) | (static_cast<std::uint16_t>(frame.data[1]) << 8); // Combine lower and upper bytes
    return rawSpeed * factor;
}

int main() {
    std::vector<double> speeds = { 0, 0.29, 87, -5, 130.55, 300, 320 };
    CanFrame frame {0x100, 2, {0}};
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& speed : speeds) {
        if (isValidSpeed(speed)) {
            std::cout << "Velocita: " << speed << " km/h -> grezzo " << speedToRaw(speed) << "\n";
            writeSpeed(frame, speed);
            std::cout << "Trama: " << toCandump(frame) << "\n";
            std::cout << "Decodifica: " << readSpeed(frame) << " km/h\n";
        } else {
            std::cerr << "Velocita scartata: " << speed << "\n";
        }
    }
    return 0;
}
