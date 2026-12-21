#include <iostream>
#include <vector>
#include <iomanip>
double minSpeed(const std::vector<double>& speeds){ 
    double min = speeds[0]; 
    for (double speed : speeds) { // Loop through each speed in the vector
        if (speed < min) {
            min = speed;
        }
    }
    return min; 
}

double maxSpeed(const std::vector<double>& speeds){
    double max = speeds[0];
    for (double speed : speeds) {
        if (speed > max) {
            max = speed;
        }
    }
    return max;
}

double averageSpeed(const std::vector<double>& speeds){
    double sum = 0;
    for (double speed : speeds) {
        sum += speed;
    }
    return sum / speeds.size();
}

int main(){
    std::vector<double> speeds = {};
    double x;
    while (std::cin >> x) { // Read speeds from standard input until EOF
        if (x < 0 || x > 300) { // Check for invalid speeds
            std::cerr << "Valore scartato: " << x;
            continue;
        }
        speeds.push_back(x);       
    }

    if (speeds.empty()){ //if every speed is invalid
        std::cerr << "\nErrore: nessun valore valido";
        return 1;
    } else {
        std::cout << "Campioni: " << speeds.size() << "\n";
        std::cout << "Minimo: " << std::setprecision(2) << minSpeed(speeds) << "km/h\n";
        std::cout << "Massimo: " << std::setprecision(2) << maxSpeed(speeds) << "km/h\n";
        std::cout << "Media: " << std::setprecision(2) << averageSpeed(speeds) << "km/h\n";
    } 
    return 0;
}