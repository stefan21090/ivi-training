#include "can_frame.h"

#include <iomanip>
#include <sstream>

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

bool appendByte(CanFrame& frame, uint8_t byte) {
    if (frame.length >= 8){
        return false;
    }
    frame.data[frame.length] = byte;
    frame.length++;
    return true;
}
