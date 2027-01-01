#include "can_socket.h"
#include "speed_signal.h"

#include <chrono>
#include <iostream>
#include <thread>

int main () {
    CanSocket bus("vcan0");
    if (!bus.isOpen()){
        return 1;
    }
    for (int i=1; i < 6; i++) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        CanFrame frame {0x100, 0, {}};
        writeSpeed(frame, i*10);
        if (bus.send(frame)){
            std::cout << "Inviata: " << toCandump(frame) << "\n";
        }else {
            std::cerr << "Invio non riuscito: " << toCandump(frame) << "\n";
        }
    }

    return 0;
}
