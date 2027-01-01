#include "can_socket.h"

#include <iostream>

#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/time.h>

CanSocket::CanSocket(const std::string& interfaceName) {
    // 1. Chiede a Linux un collegamento CAN: riceve un numero
    int number = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (number < 0) {
        std::cerr << "Errore: CAN non disponibile\n";
        return;
    }

    // 2. Lo collega all'interfaccia scelta (vcan0)
    sockaddr_can address{};
    address.can_family = AF_CAN;
    address.can_ifindex = static_cast<int>(if_nametoindex(interfaceName.c_str()));
    if (address.can_ifindex == 0 ||
        bind(number, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::cerr << "Errore: impossibile aprire " << interfaceName << "\n";
        close(number);
        return;
    }

    // read aspetta al massimo 100 ms, poi restituisce -1
    timeval timeout{0, 100000};
    setsockopt(number, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    // 3. Tutto riuscito: conserva il numero
    socket_ = number;
}

CanSocket::~CanSocket() {
    if (socket_ >= 0) {
        close(socket_);
    }
}

bool CanSocket::isOpen() const {
    if(socket_ >= 0){
        return true;
    }else {
        return false;
    }
}

bool CanSocket::send(const CanFrame& frame) {
    if(!isValid(frame)){
        return false;
    }
    can_frame raw{};
    raw.can_id = frame.id;
    raw.len = frame.length;
    for (int i=0; i < frame.length; i++){
        raw.data[i] = frame.data[i];
    }
    ssize_t sent = write(socket_, &raw, sizeof(raw));
    if(sent == -1){
        return false;
    }
    return true;
}

bool CanSocket::receive(CanFrame& frame) {
    can_frame raw{};
    ssize_t received = read(socket_, &raw, sizeof(raw));
    if (received == -1){
        return false;
    }
    frame.id = raw.can_id;
    frame.length = raw.len;
    for (int i=0; i < frame.length; i++){
        frame.data[i] = raw.data[i];
    }
    return true;
}
