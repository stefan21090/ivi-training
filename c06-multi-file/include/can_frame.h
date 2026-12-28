#pragma once

#include <array>
#include <cstdint>
#include <string>

struct CanFrame {
    uint16_t id;
    uint8_t length;
    std::array<uint8_t, 8> data;
};

bool isValid(const CanFrame& frame);

std::string toCandump(const CanFrame& frame);

bool appendByte(CanFrame& frame, uint8_t byte);
