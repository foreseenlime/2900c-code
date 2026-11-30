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

            claw_piston.set_value(false);
        }

        void Lift::driver_functions() {
            // move dr4b up
            if(Controller.get_digital(LIFT_DOWN)) {lift_voltage = -12000;}

            // move dr4b down
            else if(Controller.get_digital(LIFT_UP)) {lift_voltage = 12000;}

            // stop lift
            else {lift_voltage = 0;}

            // ---------claw functions------------------------------------------------------
            // close claw
            if(Controller.get_digital(CLAW_TOGGLE)) {claw_state = !claw_state;}

            set_lift_state(lift_voltage, claw_state); 

            // for finding ideal motor units
            Console.printf(
                "Lift1: %.2lf\nLift2: %.2lf",
                lift_1.get_position(),
                lift_2.get_position()
            );

            // print all temps to brain screen
            // Console.printf("Lift:\n");
            // Console.printf(
            //     "dr4b1: %.0lf, dr4b2: %.0lf, claw: %.0lf, wrist: %.0lf",
            //     lift_1.get_temperature(), lift_2.get_temperature(), 
            //     claw_motor.get_temperature(), wrist_motor.get_temperature()
            // );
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