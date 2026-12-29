#include "average_speed.h"

#include "speed_signal.h"

double averageSpeed(const std::vector<CanFrame>& frames) {
    double sum = 0.0;
    int count = 0;

    for (const auto& frame : frames) {
        if (frame.id == 0x100) {
            double speed = readSpeed(frame);
            sum += speed;
            count++;
        }
    }
    if (count == 0){
        return 0;
    }

    return sum / count;
}
