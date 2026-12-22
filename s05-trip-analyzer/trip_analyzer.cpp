#include <iostream>
#include <vector>
#include <iomanip>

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

private:                            // accessibile solo dentro la classe
    std::vector<Sample> samples_;   // vettore di campioni accettati
    double limit_kmh_;              // limite di velocità
};

int main() {
    std::vector<Sample> samples = { //vettore di campioni grezzi
        {0, 0}, {10, 35.5}, {20, 52}, {30, -5}, {40, 61.25}, {50, 50}
    };

    TripAnalyzer analyzer(50.0);

    for (const auto& sample : samples) { // samples > add > samples_
        if (!analyzer.add(sample)) {
            std::cerr << "Campione scartato: t=" << sample.time_s << " v=" << sample.speed_kmh << "\n";
        } //rifiuto
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Campioni: " << analyzer.count() << "\n";
    std::cout << "Massimo: " << analyzer.maxSpeed() << " km/h\n";
    std::cout << "Media: " << analyzer.averageSpeed() << " km/h\n";
    std::cout << "Oltre il limite: " << analyzer.overLimitCount() << "\n";

    return 0;
}
