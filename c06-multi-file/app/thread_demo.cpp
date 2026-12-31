#include <chrono>     // milliseconds
#include <iostream>   // cout
#include <thread>     // std::thread, sleep_for

void receiveFrames(){
    for(int i = 0; i < 5; i++){
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "Ricevitore: trama " << i+1 << "\n";
    }
}

void updateDisplay(){
    for(int i = 0; i < 3; i++){
        std::this_thread::sleep_for(std::chrono::milliseconds(350));
        std::cout << "Cruscotto: aggiornamento " << i+1 << "\n";
    }
}

int main() {
    std::cout << "Inizio\n";
    std::thread receiver(receiveFrames);
    std::thread display(updateDisplay);
    receiver.join();
    display.join();
    std::cout << "Fine\n";
    return 0;
}
