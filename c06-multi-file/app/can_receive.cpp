#include "can_socket.h"
#include "speed_signal.h"

#include <iostream>
#include <csignal>

volatile std::sig_atomic_t g_running = 1;

void onStop(int) {
    g_running = 0;
}

int main(){
    std::signal(SIGINT, onStop);
    std::signal(SIGTERM, onStop);
    CanSocket bus("vcan0");
    if(!bus.isOpen()){
        return 1;
    }
    CanFrame frame{0, 0, {}};
    int counter=0;
    while(g_running){
        if(!bus.receive(frame)){
            continue;
        }
        if(frame.id == 0x100){
            std::cout << "Velocita: " << readSpeed(frame) << " km/h\n";
        }
        counter++;
    }
    std::cout << "Trame ricevute: " << counter << "\n";
    return 0;
}
