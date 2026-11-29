#include "main.h"

namespace subsystems {
    
    // dr4b class

        // constructor
        Lift::Lift(
            std::int8_t dr4b_port1, std::int8_t dr4b_port2,
            std::uint8_t encoder_port_top, std::uint8_t encoder_port_bottom,
            std::uint8_t claw_piston_port, std::int8_t wrist_port):

        dr4b_motor1(pros::Motor(dr4b_port1, pros::MotorGearset::red)),
        dr4b_motor2(pros::Motor(dr4b_port2, pros::MotorGearset::red)),
        dr4b_encoder(pros::adi::Encoder(encoder_port_top, encoder_port_bottom)),

        claw_piston(pros::adi::Pneumatics(claw_piston_port, true)),
        wrist_motor(pros::Motor(wrist_port))
        {
            dr4b_motor1.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            dr4b_motor2.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            wrist_motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

            claw_piston.set_value(false);

            dr4b_encoder.reset();
            wrist_motor.tare_position();
        }

        void Lift::set_lift_state(double lift_speed, bool claw_state, double wrist_position) {
            dr4b_motor1.move_velocity(floor(lift_speed));
            // double motor2_speed = std::clamp<double>((lift_speed - 10), 0, 127);
            dr4b_motor2.move_velocity(floor(lift_speed));
            claw_piston.set_value(claw_state);
            wrist_motor.move_velocity(floor(wrist_position));

            // if either voltage is 0 brake them
            if(lift_speed == 0) {
                dr4b_motor1.brake();
                dr4b_motor2.brake();
            }
            if(wrist_position == 0) {wrist_motor.brake();}

            // if( // if wrist motor is within the accepted range, brake
            //     (wrist_motor.get_position() < wrist_position + 3) && 
            //     (wrist_motor.get_position() > wrist_position - 3))
            //     {
            //         wrist_motor.brake();
            //     }
        }

        void Lift::lift_functions() {
            // move dr4b up
            if(Controller.get_digital(LIFTDOWN)) {dr4b_speed = -100;}

            // move dr4b down
            else if(Controller.get_digital(LIFTUP)) {dr4b_speed = 100;}

            // stop lift
            else {dr4b_speed = 0;}

            // ---------claw functions------------------------------------------------------
            // close claw
            if(Controller.get_digital(CLAWCLOSE)) {claw_state = false;}

            // open claw
            else if(Controller.get_digital(CLAWOPEN)) {claw_state = true;}

            // toggle claw downwards for intaking
            if(Controller.get_digital(CLAWDOWN)) {wrist_position = -150;}
            
            // toggle claw upwards for scoring
            else if(Controller.get_digital(CLAWUP)) {wrist_position = 150;}

            else {wrist_position = 0;}

            set_lift_state(dr4b_speed, claw_state, wrist_position); 
            
            // print all temps to brain screen
            // console.printf("Lift:\n");
            // console.printf(
            //     "dr4b1: %.0lf, dr4b2: %.0lf, claw: %.0lf, wrist: %.0lf",
            //     dr4b_motor1.get_temperature(), dr4b_motor2.get_temperature(), 
            //     claw_motor.get_temperature(), wrist_motor.get_temperature()
            // );
        }
}