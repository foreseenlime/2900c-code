#pragma once
#include "main.h"

namespace subsystems {

    class Drivetrain {
        public:
            // odom & motor devices in public so they can be accessed for odom
            pros::Imu imu;
            pros::Rotation horizontal;
            pros::Rotation vertical;

            pros::Motor left_front;
            pros::Motor left_back;
            pros::Motor right_front;
            pros::Motor right_back;

            // constructor
            Drivetrain(
                std::int8_t left_front_port,
                std::int8_t left_back_port, 
                std::int8_t right_front_port,
                std::int8_t right_back_port,
                std::int8_t imu_port,
                std::int8_t horizontal_port,
                std::int8_t vertical_port
            );

            /**
             * @brief Sets the voltage for each motor in the drivetrain (-127 - 127)
             * 
             * @param motor_inputs Struct containing all motor input values
             */
            void set_drive_state(Motor_Inputs motor_inputs);
            void drive_functions();
            void set_brake_mode(enum pros::motor_brake_mode_e brake_mode);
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