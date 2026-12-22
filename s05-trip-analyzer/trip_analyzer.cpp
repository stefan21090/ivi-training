#include <iostream>
#include <vector>

struct Sample {
    double time_s;
    double speed_kmh;
};

class TripAnalyzer {
public:
    explicit TripAnalyzer(double limit_kmh) : limit_kmh_(limit_kmh) {}   // costruttore

    bool add (const Sample& sample) {   // aggiunge un campione valido
        if (sample.speed_kmh < 0 || sample.speed_kmh > 300) {
            return false;
        }
        samples_.push_back(sample);
        return true;
    }

    int count() const {
        return samples_.size();   // ritorna il numero di campioni
    }

private:                        // accessibile solo dentro la classe
    std::vector<Sample> samples_;   // vettore di campioni
    double limit_kmh_;         // limite di velocità
};

int main (){
    TripAnalyzer analyzer(50.0);   // crea un oggetto TripAnalyzer con limite di velocità 50 km/h
    analyzer.add({0.0, 10.0});   // aggiunge un campione valido
    analyzer.add({5.0, -20.0});  // aggiunge un campione non valido (tempo negativo)
    std::cout << "Numero di campioni: " << analyzer.count() << "\n";   // stampa il numero di campioni
    return 0;
}
