#include <iostream>
#include <thread>
#include <chrono>
#include <csignal>

class Ecu {
public:
    Ecu(){
        std::cout << "Accesa: centralina\n";
    }
    ~Ecu() {
        std::cout << "Spenta: centralina\n";
    }
};

volatile std::sig_atomic_t g_running = 1;

void onStop(int) {
    g_running = 0;
}

int main () {
    const int periodo=500;
    std::signal(SIGINT, onStop);
    std::signal(SIGTERM, onStop);
    Ecu centralina;
    std::cout << "Periodo: " << periodo << " ms\n";
    int count=1;
    while (g_running) // continua fin quando la var vale 1, sennò esce
    {
        std::cout << "Trama " << count << " inviata\n" ;
        std::this_thread::sleep_for(std::chrono::milliseconds(periodo));
        count ++;
    }
    std::cout << "Arresto richiesto\nTrame inviate: " << count-1 << "\n";
    return 0;
}
