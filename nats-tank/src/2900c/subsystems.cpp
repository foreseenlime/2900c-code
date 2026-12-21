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
        lift_1(pros::Motor(lift_1_port, pros::MotorGearset::red)),
        lift_2(pros::Motor(lift_2_port, pros::MotorGearset::red)),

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
            // toggle claw
            if(Controller.get_digital_new_press(CLAW_TOGGLE)) {claw_state = !claw_state;}

            // manual control scheme
            if(manual_control == true) {
                // move lift down only if position is below 0
                if(
                    Controller.get_digital(LIFT_DOWN) //&&
                    //lift_height <= 0 // removed for now
                ) {lift_voltage = -12000;}

                // move lift up
                else if(Controller.get_digital(LIFT_UP)) {lift_voltage = 12000;}

                // stop lift
                else {lift_voltage = 0;}
            }

            // so basically idk how to make it work
            // during opcontrol, as i dont really know how i could effectively
            // work a pid controller into something other than autonomous
            // (mainly because i need to figure out how to make it work
            // asyncronously and idk how to do that)

            // preset heights control scheme (uses pid wow)
            else {
                // update target height
                // down
                if(
                    Controller.get_digital_new_press(LIFT_DOWN) &&
                    target_height <= 0
                ) {target_level -= 1;}
                // up
                else if(Controller.get_digital_new_press(LIFT_UP)) {
                    target_level += 1;
                }

                //lift_voltage = lift_pid(target_level);
            }
            
            set_lift_state(lift_voltage, claw_state);

            // change lift control scheme
            if(Controller.get_digital_new_press(LIFT_SCHEME)) {manual_control = !manual_control;}
        }

        void Lift::set_lift_height(int target_level, double timeout) {
            // reset some pid values
            lift_prev_error = 0;
            lift_integral = 0;

            // set target and timeout
            target_height = target_level; // as opposed to using the map, this is probably
                                            // better for the sake of options in auton
            time_finished = pros::millis() + timeout;

            // enable pid and set target level
            is_using_pid = true;
        }

        double Lift::get_lift_height() {return (lift_1.get_position() + lift_2.get_position()) / 2;}

        double Lift::calculate_pid(double target) {
            // set error (already got it from dictionary in the set_lift_height() function)
            lift_error = target - get_lift_height();

            // get integral
            lift_integral += lift_error;
            // george gillards paper says that the following line
            // might not be good for (for example,) an arm lifting a weight
            // so its commented out
            // if(lift_error <= 0) {lift_integral = 0;}

            // limit integral in both directions
            if(lift_integral > LIFT_MAX_INT) {lift_integral = LIFT_MAX_INT;}
            if(lift_integral < -LIFT_MAX_INT) {lift_integral = -LIFT_MAX_INT;}

            // get derivative
            lift_derivative = lift_error - lift_prev_error;
            lift_prev_error = lift_error;

            // set voltage
            return lift_error*LIFT_KP + lift_integral*LIFT_KI + lift_derivative*LIFT_KD;
        }

        void Lift::lift_task() {
            while(true) {
                // only run pid if needed
                if(is_using_pid) {
                    // exit pid if timeout or setpoint is reached
                    if(
                        time_finished < pros::millis() ||
                        std::abs(target_height - get_lift_height()) <= LIFT_DEADZONE
                    ) {
                        is_using_pid = false;
                        set_lift_state(0, claw_state);
                        continue;
                    }

                    lift_voltage = calculate_pid(target_height);
                    set_lift_state(lift_voltage, claw_state);
                }
                pros::delay(10);
            }
        }

        void Lift::set_lift_state(double lift_voltage, bool claw_state) {
            lift_voltage = std::clamp(lift_voltage, -12000.0, 12000.0);

            lift_1.move_voltage(floor(lift_voltage));
            lift_2.move_voltage(floor(lift_voltage));
            claw_piston.set_value(claw_state);

            // if either voltage is 0 brake them
            if(lift_voltage == 0) {
                lift_1.brake();
                lift_2.brake();
            } // ASK ALISTER IF THERE IS A BETTER WAY TO DO THIS (LIKE AUTOMATICALLY)
        }

    // toggle class

        // constructor
        Toggle::Toggle(
            std::int8_t toggle_1_port,
            std::int8_t toggle_2_port
        ):

        toggle_1(pros::Motor(toggle_1_port)),
        toggle_2(pros::Motor(toggle_2_port))
        {
            toggle_1.set_brake_mode(MOTOR_BRAKE_HOLD);
            toggle_2.set_brake_mode(MOTOR_BRAKE_HOLD);
        }

        void driver_functions() {

        }
}