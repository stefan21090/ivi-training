#include "speed_signal.h"

#include <vector>
#include <iomanip>
#include <iostream>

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
