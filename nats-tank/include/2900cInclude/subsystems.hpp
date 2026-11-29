#pragma once
#include "main.h"

namespace subsystems {

    class Drivetrain {
        public:
            pros::MotorGroup left_motors;
            pros::MotorGroup right_motors;

            pros::Imu imu;
            pros::Rotation horizontal;
            pros::Rotation vertical;

            Drivetrain(
                std::int8_t left_1_port, std::int8_t left_2_port,
                std::int8_t right_1_port, std::int8_t right_2_port,
                std::int8_t imu_port,
                std::int8_t horizontal_port, std::int8_t vertical_port
            );

            void drive_functions();
            void set_drive_state(double left_voltage, double right_voltage);
            void set_brake_mode(pros::motor_brake_mode_e brake_mode);

            // motor group getters for lemlib
            pros::MotorGroup& get_left_motors() {return left_motors;}
            pros::MotorGroup& get_right_motors() {return right_motors;}

            // tracking wheel getters for lemlib
            pros::Rotation& get_horizontal() {return horizontal;}
            pros::Rotation& get_vertical() {return vertical;}

            // imu getter for lemlib
            pros::Imu& get_imu() {return imu;}
    };

    class Lift {

        private:
            pros::adi::Pneumatics claw_piston;
            bool claw_state;
            pros::Motor wrist_motor;
            double wrist_position;

            pros::Motor dr4b_motor1;
            pros::Motor dr4b_motor2;
            pros::adi::Encoder dr4b_encoder;
            double dr4b_speed;

        public:
            // constructor
            Lift( // changing the datatype of all the port variables made it possible to use them in motor groups as intended!!!!!!!!!!!!!! include in design book!!!!!!!!!
                std::int8_t dr4b_port1,
                std::int8_t dr4b_port2,
                std::uint8_t encoder_port_top,
                std::uint8_t encoder_port_bottom,
                std::uint8_t claw_piston_port,
                std::int8_t wrist_port
            );

            /**
             * @brief Sets the voltage + piston state of the claw and dr4b
             * 
             * @param lift_speed Speed that the lift motors move (-100 - 100)
             * @param claw_speed Speed that the claw motor moves (-200 - 200)
             * @param wrist_speed Position of claw motor ()
             */
            void set_lift_state(double lift_speed, bool claw_state, double wrist_position);
            void lift_functions();

    };
}