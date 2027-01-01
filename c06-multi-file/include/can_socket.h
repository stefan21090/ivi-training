#pragma once

#include "can_frame.h"

#include <string>

class CanSocket {
public:
    explicit CanSocket(const std::string& interfaceName);
    ~CanSocket();

    CanSocket(const CanSocket&) = delete;
    CanSocket& operator=(const CanSocket&) = delete;

    bool isOpen() const;
    bool send(const CanFrame& frame);
    bool receive(CanFrame& frame);

private:
    int socket_ = -1;  // -1 = chiuso
};
