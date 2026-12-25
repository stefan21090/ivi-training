#include <iostream>
#include <string>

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

void printStatus(const Ecu& ecu) {
    std::cout << ecu.status() << "\n";
}

int main() {
    {
        EngineEcu motore(2450);
        BodyEcu carrozzeria(1);
        printStatus(motore);
        printStatus(carrozzeria);
        std::cout << "Ultima riga del blocco\n";
    }
    return 0;
}
