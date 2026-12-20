#include "main.h"

int sign(double num) {
    if(num >= 0) {return 1;}
    else {return -1;}
}

double scale_power(double input, double max_input, double k) {
    return k * (pow(input, 3) / pow(max_input, 2)) + ((1 - k) * input);
}

double analog_to_volt(double analog) {
    return 12000 * (analog / 127);
}

// convert degrees to radians
double get_rad(double deg) {
    return (deg / 180) * M_PI;
}

// convert radians to degrees
double get_deg(double rad) {
    return (rad / M_PI) * 180;
}

// convert rotation sensor degrees to distance
// distance = rotations * circumference
double deg_to_dist(double deg, double diameter) {
    return (deg / 360) * (diameter * M_PI);
}

// thread for printing position
void print_odom() {
    while(true) {
        Console.clear();
        Console.printf(
            "X: %.2f\nY: %.2f\nTheta: %.2f\nLift: %.0lf",
            auton_chassis.getPose().x,
            auton_chassis.getPose().y,
            auton_chassis.getPose().theta,
            lift.get_lift_height()
        );
        pros::delay(100);
    }
}