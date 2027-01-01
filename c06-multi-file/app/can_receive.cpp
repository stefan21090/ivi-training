#include "can_socket.h"
#include "speed_signal.h"

#include <iostream>

int main(){
    CanSocket bus("vcan0");
    if(!bus.isOpen()){
        return 1;
    }
    CanFrame frame{0, 0, {}};
    while(bus.receive(frame)){
        if(frame.id == 0x100){
            std::cout << "Velocita: " << readSpeed(frame) << " km/h\n";
        }
    }
    return 0;
}
