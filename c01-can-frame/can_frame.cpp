#include <cstdint>
#include <array>
#include <vector>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

struct CanFrame {
    uint16_t id;
    uint8_t length;
    std::array<uint8_t, 8> data;
};

bool isValid(const CanFrame& frame) {
        if (frame.length > 8 || frame.id > 0x7FF) {
            return false;
        }
        return true;
    }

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

int main() {
    std::vector<CanFrame> canFrames {
        {0x100, 2, {0xFC, 0x21}},
        {0x7FF, 8, {0xDE, 0xAD, 0xBE, 0xEF, 0x00, 0x01, 0x02, 0x03}},
        {0x001, 0, {}},
        {0x800, 2, {0x11, 0x22}},
        {0x00A, 3, {0xA, 0x00, 0xFF}},
        {0x100, 9, {0x01}}
    };
    for (const auto& frame : canFrames) {
        if (!isValid(frame)) {
            std::cerr << "Trama scartata: id=" << frame.id << " length=" << static_cast<int>(frame.length) << "\n";
        }else{
            std::cout << toCandump(frame) << "\n";
        }
    }

    return 0;
}
