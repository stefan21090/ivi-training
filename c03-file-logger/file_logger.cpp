#include <iostream>
#include <cstdio>
#include <string>

class FileLogger {
public:
    explicit FileLogger (const std::string& p) : path_(p), file_(std::fopen(path_.c_str(), "w")) {
        if (!file_) {
            std::cerr << "Errore: impossibile aprire " << path_ << "\n";
        } else {
            std::cout << "Aperto: " << path_ << "\n";
        }
    }
    ~FileLogger() {
        if (file_) {
            std::fclose(file_);
            std::cout << "Chiuso: " << path_ << "\n";
        }
    }
    private:
        const std::string path_;
        std::FILE* file_;
};

int main() {
    {
        FileLogger logger("build/can.log");
        std::cout << "Dentro il blocco\n";
    }
    std::cout << "Fuori dal blocco\n";
    FileLogger logger("cartella_inesistente/can.log");
    return 0;
}
