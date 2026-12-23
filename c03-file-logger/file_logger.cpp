#include <iostream>
#include <cstdio>
#include <string>
#include <vector>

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
    bool write(const std::string& line){
        if(!file_){
            return false;
        }
        std::fputs(line.c_str(), file_);
        std::fputs("\n", file_);
        return true;
    }

    FileLogger(const FileLogger&) = delete; // Disabilita il costruttore di copia
    FileLogger& operator=(const FileLogger&) = delete;

    private:
        const std::string path_;
        std::FILE* file_;
};

bool saveFrames(const std::string& path, const std::vector<std::string>& frames){
    FileLogger logger(path);
    for(const auto& frame : frames){
        if(frame.empty()){
            std::cerr << "Trama vuota: salvataggio interrotto\n";
            return false;
        }
        if(!logger.write(frame)){
            return false;
        }
    }
    return true;
}

int main() {
    {
        FileLogger logger("build/can.log");
        std::cout << "Dentro il blocco\n";
    }
    std::cout << "Fuori dal blocco\n";
    FileLogger logger("cartella_inesistente/can.log");
    std::vector<std::string> frames = {"100#FC21", "200#DEAD"};
    if(saveFrames("build/completo.log", frames)){
        std::cout << "Salvataggio completo\n";
    }else{
        std::cout << "Salvataggio non completo\n";
    }
    std::vector<std::string> frames2 = {"100#FC21", "", "200#DEAD"};
    if(saveFrames("build/interrotto.log", frames2)){
        std::cout << "Salvataggio completo\n";
    }else{
        std::cout << "Salvataggio non completo\n";
    }
    return 0;
}
