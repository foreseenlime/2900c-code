#include "main.h"

namespace subsystems {

    // constructor

    Drivetrain::Drivetrain(
        std::int8_t left_1_port, std::int8_t left_2_port,
        std::int8_t right_1_port, std::int8_t right_2_port,
        std::int8_t imu_port,
        std::int8_t horizontal_port, std::int8_t vertical_port
    ):

    left_motors(pros::MotorGroup({left_1_port, left_2_port}, pros::MotorGearset::blue)),
    right_motors(pros::MotorGroup({right_1_port, right_2_port}, pros::MotorGearset::blue)),

    imu(pros::Imu(imu_port)),
    horizontal(pros::Rotation(horizontal_port)),
    vertical(pros::Rotation(vertical_port))
    {
        horizontal.reset_position();
        vertical.reset_position();
    }

    void Drivetrain::drive_functions() {
        double left_power = Controller.get_analog(ANALOG_LEFT_Y);
        double right_power = Controller.get_analog(ANALOG_RIGHT_Y);

        // scale power
        left_power = scale_power(left_power, 127, ANALOG_SCALE);
        right_power = scale_power(right_power, 127, ANALOG_SCALE);

        // convert to voltage
        left_power = analog_to_volt(left_power);
        right_power = analog_to_volt(right_power);

        set_drive_state(left_power, right_power);
    }

    void Drivetrain::set_drive_state(double left_voltage, double right_voltage) {
        left_motors.move_voltage(floor(left_voltage));
        right_motors.move_voltage(floor(right_voltage));
    }
}

// lemlib chassis setup

// drivetrain
lemlib::Drivetrain auton_drivetrain (
    &drivetrain.get_left_motors(), &drivetrain.get_right_motors(),
    TRACKWIDTH, DRIVE_DIAM, DRIVE_RPM, HORIZONTAL_DRIFT
);

// tracking wheels
lemlib::TrackingWheel horizontal_tracker(
    &drivetrain.get_horizontal(),
    TRACKER_DIAM, HORIZONTAL_OFFSET
);
lemlib::TrackingWheel vertical_tracker(
    &drivetrain.get_vertical(),
    TRACKER_DIAM, VERTICAL_OFFSET
);

// combine sensors
lemlib::OdomSensors sensors(
    &vertical_tracker, nullptr,
    &horizontal_tracker, nullptr,
    &drivetrain.get_imu()
);

// pid settings
lemlib::ControllerSettings linear_settings(
    LIN_KP, LIN_KI, LIN_KD, 
    LIN_ANTI_WINDUP,
    LIN_SMALL_ERROR, LIN_SMALL_TIMEOUT,
    LIN_LARGE_ERROR, LIN_LARGE_TIMEOUT,
    LIN_SLEW
);
lemlib::ControllerSettings angular_settings(
    ANG_KP, ANG_KI, ANG_KD, 
    ANG_ANTI_WINDUP,
    ANG_SMALL_ERROR, ANG_SMALL_TIMEOUT,
    ANG_LARGE_ERROR, ANG_LARGE_TIMEOUT,
    ANG_SLEW
);

// chassis for auton control
lemlib::Chassis auton_chassis(
    auton_drivetrain,
    linear_settings, angular_settings,
    sensors
);