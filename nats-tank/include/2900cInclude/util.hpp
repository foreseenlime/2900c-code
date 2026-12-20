#pragma once

/**
 * @brief Returns the sign of a number (1, -1)
 */
int sign(double num);

/**
 * @brief Change scaling of motor power values
 * 
 * @param k Scaling variable (0 - 1)
 */
// the version of this function that uses k was taken from aura's code — thanks alister
double scale_power(double input, double max_input, double k);

/**
 * @brief Convert analog to motor voltage
 */
double analog_to_volt(double analog);

/**
 * @brief Converts degrees to radians
 */
double get_rad(double deg);

/**
 * @brief Converts radians to degrees
 */
double get_deg(double rad);

/**
 * @brief Convert rotation sensor degrees to distance
 */
double deg_to_dist(double deg, double diameter);

/**
 * @brief Struct for a position on the field
 * 
 * @param x Horizontal position, in inches
 * @param y Vertical position, in inches
 * @param heading Direction that robot is facing, in radians
 */
struct Pose {
    double x, y, heading;
};

// odom printing function for thread
void print_odom();