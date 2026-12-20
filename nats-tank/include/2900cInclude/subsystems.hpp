#pragma once
#include "main.h"

namespace subsystems {

    class Drivetrain {
        public:
            pros::MotorGroup left_motors, right_motors;
            bool tank_drive = true;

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
            double lift_voltage, target_height, time_finished;
            double lift_error, lift_prev_error, lift_integral, lift_derivative;
            bool manual_control, is_using_pid = false;
            int target_level = 0;
            // height presets defined here cause im a chud idk
            std::unordered_map<int, double> height_presets = {
                {0, LIFT_L0},
                {1, LIFT_L1},
                {2, LIFT_L2},
                {3, LIFT_L3}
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
            void set_lift_height(int _target_level, double timeout);
            void lift_task();
            double calculate_pid(double target);
            double get_lift_height();
    };

    class Toggle {

        private:
            pros::Motor toggle_1, toggle_2;
            double toggle_voltage;

        public:
            Toggle(
                std::int8_t toggle_1_port,
                std::int8_t toggle_2_port
            );

            void driver_functions();
            void set_toggle_state();
    };
}