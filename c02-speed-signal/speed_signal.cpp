#include <iostream>
#include <cmath>
#include <cstdint>
#include <vector>
#include <iomanip>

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

int main() {
    std::vector<double> speeds = { 0, 0.29, 87, -5, 130.55, 300, 320 };
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& speed : speeds) {
        if (isValidSpeed(speed)) {
            std::cout << "Velocita: " << speed << " km/h -> grezzo " << speedToRaw(speed) << "\n";
        } else {
            std::cerr << "Velocita scartata: " << speed << "\n";
        }
    }
    return 0;
}
