#include "main.h"

namespace autons {
    // TOGGLE, PRELOAD, BOTH YELLOWS ON LINE BETWEEN OUR TWO QUADRANTS,
    // ONLY SCORES ON GOALS IN OUR QUADRANT
    void driverside_midyellows() {
        // starts at the middle of the driver side
        // re measure the starting x pos, this might be incorrect for an actual field
        auton_chassis.setPose(-65.63, 0, 90);

        // drive forward & turn
        auton_chassis.moveToPoint(-46.4, 0, 1000);
        auton_chassis.turnToHeading(180, 600);

        // lift lift
        lift.set_lift_state(12000, false);
        pros::delay(500);
        lift.set_lift_state(0, false);

        // drive towards goal
        auton_chassis.moveToPoint(-46.4, -17.5, 1500);
        pros::delay(1000);

        // lower lift
        lift.set_lift_state(-6000, false);
        pros::delay(650);
        // drop preload
        lift.set_lift_state(0, true);
        pros::delay(200);
        // reverse
        auton_chassis.moveToPoint(-46.4, -5, 800, {.forwards = false});

        // drive to pin&cup
        auton_chassis.moveToPose(-31.5, -17.3, 128.5, 2500);
        pros::delay(500);
        auton_chassis.moveToPoint(-27.5, -20.5, 1000, {.maxSpeed = 50});
        pros::delay(750);

        // pickup pin&cup
        lift.set_lift_state(0, false);
        pros::delay(250);
        lift.set_lift_state(12000, false);
        pros::delay(250);
        lift.set_lift_state(0, false);

        // point towards goal
        auton_chassis.moveToPoint(-20.85, -26.5, 500);
        auton_chassis.turnToHeading(270, 800);

        // move to goal while lifting lift

        // drop pin&cup

        // reverse & lower lift

        // drive to second pin&cup

        // pick up second pin&cup

        // point towards goal and lift lift

        // drive towards other goal

        // drop pin&cup
    }

    void liftpid_test() {
        lift.set_lift_height(2, 5000);
    }
}