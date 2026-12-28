#include <iostream>
#include <thread>
#include <chrono>

class Ecu {
public:
    Ecu(){
        std::cout << "Accesa: centralina\n";
    }
    ~Ecu() {
        std::cout << "Spenta: centralina\n";
    }
};

int main () {
    const int periodo=500;
    Ecu centralina;
    std::cout << "Periodo: " << periodo << " ms\n";
    int count=1;
    while (1)
    {
        std::cout << "Trama " << count << " inviata\n" ;
        std::this_thread::sleep_for(std::chrono::milliseconds(periodo));
        count ++;
    }
    return 0;
}
