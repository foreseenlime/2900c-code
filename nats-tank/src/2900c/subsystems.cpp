#include "main.h"

namespace subsystems {

    // dr4b class

        // constructor
        Lift::Lift(
            std::int8_t lift_1_port,
            std::int8_t lift_2_port,
            std::uint8_t claw_piston_port
        ):

        // find best encoder units for height presets
        lift_1(pros::Motor(lift_1_port, pros::MotorGearset::blue)),
        lift_2(pros::Motor(lift_2_port, pros::MotorGearset::blue)),

        claw_piston(pros::adi::Pneumatics(claw_piston_port, true))
        {
            lift_1.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            lift_2.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            lift_1.tare_position();
            lift_2.tare_position();
            manual_control = true;

            claw_piston.set_value(false);
        }

        void Lift::driver_functions() {
            // get height from average of both motors
            lift_height = (lift_1.get_position() + lift_1.get_position()) / 2;
            // print lift encoder values for finding height presets
            count += 1;
            if(count >= 10) {
                Console.clear();
                Console.printf("Lift: %lf", lift_height);
                count = 0;
            }

            // manual control scheme
            if(manual_control == true) {
                // move lift down only if position is below 0
                if(
                    Controller.get_digital(LIFT_DOWN) &&
                    lift_height <= 0
                ) {lift_voltage = 9000;}

                // move lift up
                else if(Controller.get_digital(LIFT_UP)) {lift_voltage = -9000;}

                // stop lift
                else {lift_voltage = 0;}
            }

            // preset heights control scheme (uses pid wow)
            else {
                // update target height
                // down
                if(
                    Controller.get_digital_new_press(LIFT_DOWN) &&
                    lift_height <= 0
                ) {target_level -= 1;}
                // up
                else if(Controller.get_digital_new_press(LIFT_UP)) {
                    target_level += 1;
                }

                // get error from dictionary
                lift_error = height_presets.at(target_level) - lift_height;

                // get integral
                lift_integral += lift_error;
                // george gillards paper says that the following line
                // might not be good for (for example,) an arm lifting a weight
                // so its commented out
                // if(lift_error <= 0) {lift_integral = 0;}
                if(lift_integral > LIFT_MAX_INT) {lift_integral = LIFT_MAX_INT;}

                // get derivative
                lift_derivative = lift_error - lift_prev_error;
                lift_prev_error = lift_error;

                // set voltage
                lift_voltage = lift_error*LIFT_KP + lift_integral*LIFT_KI + lift_derivative*LIFT_KD;
            }


            // ---------claw functions------------------------------------------------------
            // close claw
            if(Controller.get_digital(CLAW_TOGGLE)) {claw_state = !claw_state;}

            set_lift_state(lift_voltage, claw_state);

            // change lift control scheme
            if(Controller.get_digital_new_press(LIFT_SCHEME)) {manual_control = !manual_control;}
        }

        void Lift::set_lift_state(double lift_voltage, bool claw_state) {
            lift_1.move_voltage(floor(lift_voltage));
            lift_2.move_voltage(floor(lift_voltage));
            claw_piston.set_value(claw_state);

            // if either voltage is 0 brake them
            if(lift_voltage == 0) {
                lift_1.brake();
                lift_2.brake();
            } // ASK ALISTER IF THERE IS A BETTER WAY TO DO THIS (LIKE AUTOMATICALLY)
        }
}