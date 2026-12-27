#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>

class Ecu {
public:
    virtual ~Ecu() = default;
    virtual std::string status() const = 0;

};

class EngineEcu : public Ecu {
public:
    explicit EngineEcu(int rpm) : rpm_(rpm) {} // costruttore che riceve rpm

    std::string status() const override {
        std::string text = "Motore: " + std::to_string(rpm_) + " giri";
        return text;
    }
    ~EngineEcu() {
        std::cout << "Spenta: motore\n";
    }
    private:
    int rpm_;
};

class BodyEcu : public Ecu {
    public:
    explicit BodyEcu (int OpenDoors) : OpenDoors_(OpenDoors) {}

    std::string status() const override {
        std::string text = "Porte aperte: " + std::to_string(OpenDoors_);
        return text;
    }
    ~BodyEcu() {
        std::cout << "Spenta: carrozzeria\n";
    }
    private:
    int OpenDoors_;
};

class ClimateEcu : public Ecu {
    public:
    explicit ClimateEcu (int temperature) : temperature_(temperature) {}

    std::string status() const override {
        std::string text = "Abitacolo: " + std::to_string(temperature_) + " gradi";
        return text;
    }
    ~ClimateEcu() {
        std::cout << "Spenta: clima\n";
    }
    private:
    int temperature_;
};

void printStatus(const Ecu& ecu) {
    std::cout << ecu.status() << "\n";
}

class EcuNetwork {
    public:
    void add(std::unique_ptr<Ecu> ecu){
        ecus_.push_back(std::move(ecu));
    }
    void printAll() const{
        for(const auto& ecu : ecus_){
            printStatus(*ecu);
        }
    }
    private:
    std::vector <std::unique_ptr<Ecu>> ecus_;
};

int main() {
    {
        EngineEcu motore(2450);
        BodyEcu carrozzeria(1);
        printStatus(motore);
        printStatus(carrozzeria);
        std::cout << "Ultima riga del blocco\n";
    }
    {
        std::vector <std::unique_ptr<Ecu>> ecus;
        ecus.push_back(std::make_unique<EngineEcu>(900));
        ecus.push_back(std::make_unique<BodyEcu>(0));
        for (const auto& ecu : ecus) {
            printStatus(*ecu);
        }
        std::cout << "Ultima riga del vettore\n";
    }
    {
        EcuNetwork network;
        network.add(std::make_unique<EngineEcu>(3000)); //consegno alla rete il puntatore
        auto climate = std::make_unique<ClimateEcu>(21);
        network.add(std::move(climate));
        if(!climate){
            std::cout << "climate: vuoto dopo lo spostamento\n";
        }
        network.printAll();
        std::cout << "Ultima riga della rete\n";
    }
    return 0;
}
