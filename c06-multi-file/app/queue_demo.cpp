#include "frame_queue.h"
#include <cstdint>
#include <functional>
#include <iostream>
#include <thread>

void receiveBus(FrameQueue& queue, std::uint16_t id){
    for(int i=0; i<1000000; i++){
        queue.push({id, 0, {}});
    }
}

int main() {
    FrameQueue queue;
    std::thread engine(receiveBus, std::ref(queue), 0x100);
    std::thread body(receiveBus, std::ref(queue), 0x200);
    engine.join();
    body.join();
    std::cout << "Trame attese: 2000000\nTrame in coda: " << queue.size() << "\n";
    return 0;
}
