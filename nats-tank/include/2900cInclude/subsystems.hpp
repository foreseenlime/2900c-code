#pragma once
#include "main.h"

namespace subsystems {

    class Drivetrain {
        public:
            pros::MotorGroup left_motors, right_motors;

            pros::Imu imu;
            pros::Rotation horizontal, vertical;

            Drivetrain(
                std::int8_t left_1_port, std::int8_t left_2_port,
                std::int8_t right_1_port, std::int8_t right_2_port,
                std::int8_t imu_port,
                std::int8_t horizontal_port, std::int8_t vertical_port
            );

            void drive_functions();
            void set_drive_state(double left_voltage, double right_voltage);
            void set_brake_mode(pros::motor_brake_mode_e brake_mode);
    };

    class Lift {

        private:
            pros::Motor lift_1, lift_2;
            double lift_voltage, lift_height;
            double lift_error, lift_prev_error, lift_integral, lift_derivative;
            bool manual_control;
            int target_level = 0;
            // height presets defined here cause im a chud idk
            std::unordered_map<int, double> height_presets = {
                {0, 0.0},
                {1, -565.0},
                {2, -955.0},
                {3, -1285.0}
            };

            pros::adi::Pneumatics claw_piston;
            bool claw_state;

            int count;

        public:
            // constructor
            Lift( // changing the datatype of all the port variables made it possible to use them in motor groups as intended!!!!!!!!!!!!!! include in design book!!!!!!!!!
                std::int8_t lift_1_port,
                std::int8_t lift_2_port,
                std::uint8_t claw_piston_port
            );

            void driver_functions();
            /**
             * @brief Sets the voltage + piston state of the claw and lift
             * 
             * @param lift_voltage Speed that the lift motors move (-100 - 100)
             * @param claw_state State of claw piston (true/false)
             */
            void set_lift_state(double lift_voltage, bool claw_state);
    };
}