#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2){
        std::cerr << "Uso: trip_reader <file>\n";
        return 1;
    }
    std::ifstream file(argv[1]); // Open the file specified by the first command line argument
    if (!file) { // Check if the file was opened successfully
        std::cerr << "Errore: impossibile aprire " << argv[1] << "\n";
        return 2;
    }
    std::string riga;
    int count = 0, valid_count = 0, invalid_count = 0;
    while (std::getline(file, riga)) {
        count += 1;
        if (riga.empty() || riga[0] == '#'){
            continue; // Skip empty lines or lines that are just a comment
        }
        std::istringstream flusso(riga);
        double tempo = 0;
        double velocita = 0;
        if (flusso >> tempo >> velocita) {
            std::cout << "t=" << tempo << " v=" << velocita << "\n";
            valid_count += 1;
        } else {
            std::cerr << "Riga " << count << ": formato non valido\n";
            invalid_count += 1;
        }
    }
    std::cout << "Righe valide: " << valid_count << "\n";
    std::cout << "Righe scartate: " << invalid_count << "\n";
    return 0;
}
