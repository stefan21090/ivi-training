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

    double maxSpeed() const {
        double max_speed = 0.0;
        for (const auto& sample : samples_) {
            if (sample.speed_kmh > max_speed) {
                max_speed = sample.speed_kmh;
            }
        }
        return max_speed;   // ritorna la velocità massima
    }

    double averageSpeed() const{
        if (samples_.empty()) {
            return 0.0;   // ritorna 0 se non ci sono campioni
        }
        double total_speed = 0.0;
        for (const auto& sample : samples_) {
            total_speed += sample.speed_kmh;
        }
        return total_speed / samples_.size();   // ritorna la velocità media
    }

    int overLimitCount() const{
        int over_limit_count = 0;
        for (const auto& sample : samples_) {
            if (sample.speed_kmh > limit_kmh_) {
                over_limit_count++;
            }
        }
        return over_limit_count;
    }

private:                        // accessibile solo dentro la classe
    std::vector<Sample> samples_;   // vettore di campioni
    double limit_kmh_;         // limite di velocità
};

int main (){
    TripAnalyzer analyzer(50.0);   // crea un oggetto TripAnalyzer con limite di velocità 50 km/h
    TripAnalyzer analyzer2(100.0);

    analyzer.add({0.0, 10.0});
    analyzer.add({10.0, 50.0});
    analyzer.add({20.0, 60.0});
    analyzer.add({30.0, -5.0});
    std::cout << "Numero di campioni: " << analyzer.count() << "\n";
    std::cout << "Velocità massima: " << analyzer.maxSpeed() << "\n";
    std::cout << "Velocità media: " << analyzer.averageSpeed() << "\n";
    std::cout << "Numero di campioni sopra il limite: " << analyzer.overLimitCount() << "\n";

    std::cout << "Numero di campioni: " << analyzer2.count() << "\n";
    std::cout << "Velocità massima: " << analyzer2.maxSpeed() << "\n";
    std::cout << "Velocità media: " << analyzer2.averageSpeed() << "\n";
    std::cout << "Numero di campioni sopra il limite: " << analyzer2.overLimitCount() << "\n";
    return 0;
}
