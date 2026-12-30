#include "frame_queue.h"
#include "speed_signal.h"

#include <chrono>
#include <functional>
#include <iostream>
#include <thread>

void receiveSpeed(FrameQueue& queue){
    for(int i = 1; i < 6; ++i){
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        CanFrame frame{0x100, 0, {}};
        writeSpeed(frame, i*10);
        queue.push(frame);
    }
}

void showSpeed(FrameQueue& queue){
    CanFrame frame;
    int received=0, questions=0;
    for (;received<5; questions++){
        queue.tryPop(frame);
        queue.waitPop(frame);
        received++;
        std::cout << "Velocita: " << readSpeed(frame) << " km/h\n";
    }
    std::cout << "Domande alla coda: " << questions << "\n";
}

int main(){
    FrameQueue queue;
    std::thread receiver(receiveSpeed, std::ref(queue));
    std::thread display(showSpeed, std::ref(queue));
    receiver.join();
    display.join();
    return 0;
}
