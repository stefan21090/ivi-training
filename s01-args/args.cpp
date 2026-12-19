#include <iostream>

int main(int argc, char* argv[])
{
    if(argc==1) {
        std::cerr << "Uso: ./build/args <interfaccia> [periodo_ms]\n";
        return 1;
    }
    else if(argc==2){
        std::cout << "Interfaccia: " << argv[1] << "\nPeriodo: 100 ms (default)\n";
    }
    else if (argc==3){
        std::cout << "Interfaccia: " << argv[1] << "\nPeriodo: " << argv[2] << "\n";
    }
    else {
        std::cerr << "Errore: troppi argomenti \nUso: ./build/args <interfaccia> [periodo_ms]\n";
        return 2;
        }   
    return 0;
}