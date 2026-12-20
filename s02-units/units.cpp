#include <iostream>
#include <string>
#include <iomanip>

const double KMH_PER_MPH = 1.609344;

double kmhToMph(double kmh) {
    return kmh / KMH_PER_MPH;
}

double mphToKmh(double mph) {
    return mph * KMH_PER_MPH;
}

double celsiusToFahrenheit(double c) {
    return (c * 9.0 / 5.0) + 32.0;
}

double fahrenheitToCelsius(double f) {
    return (f - 32.0) * 5.0 / 9.0;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <kmh|mph|c|f> <valore>\n";
        return 1;
    }
    std::string unit = argv[1];
    double valore = std::stod(argv[2]);
    if(unit == "kmh") {
        std::cout << std::fixed << std::setprecision(2) << valore << " km/h = " << kmhToMph(valore) << " mph\n";
    } else if(unit == "mph") {
        std::cout << std::fixed << std::setprecision(2) << valore << " mph = " << mphToKmh(valore) << " km/h\n";
    } else if(unit == "c") {
        std::cout << std::fixed << std::setprecision(2) << valore << " °C = " << celsiusToFahrenheit(valore) << " °F\n";
    } else if(unit == "f") {
        std::cout << std::fixed << std::setprecision(2) << valore << " °F = " << fahrenheitToCelsius(valore) << " °C\n";
    }else {
        std::cerr << "Unità sconosciuta: " << unit << "\n";
        return 2;
    }
    return 0;
}
