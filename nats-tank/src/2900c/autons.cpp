#include "main.h"

namespace autons {
    // TOGGLE, PRELOAD, BOTH YELLOWS ON LINE BETWEEN OUR TWO QUADRANTS,
    // ONLY SCORES ON GOALS IN OUR QUADRANT
    void driverside_midyellows() {
        // starts at the middle of the driver side
        // re measure the starting x pos, this might be incorrect for an actual field
        auton_chassis.setPose(-65.63, 0, 90);

        // drive forward & turn
        auton_chassis.moveToPoint(-46, 0, 1000);
        auton_chassis.turnToHeading(180, 600);

        // lift lift
        lift.set_lift_height(500, 200);

        // drive towards goal
        auton_chassis.moveToPoint(-46, -16.5, 1500);
        auton_chassis.moveToPoint(-46, -17.5, 500, {.maxSpeed = 50});
        pros::delay(300);

        // lower lift
        lift.set_lift_height(0, 300);
        pros::delay(200);
        // drop preload
        lift.set_lift_state(0, true);
        pros::delay(200);
        // reverse
        auton_chassis.moveToPoint(-46.4, -5, 1000, {.forwards = false});

        // drive to pin&cup
        auton_chassis.moveToPoint(-31.5, -17.3, 2000);
        auton_chassis.turnToHeading(129.5, 500);
        pros::delay(500);
        auton_chassis.moveToPoint(-27.5, -19.5, 1000, {.maxSpeed = 15});
        pros::delay(750);

        // pickup pin&cup
        lift.set_lift_state(0, false);
        pros::delay(200);
        lift.set_lift_height(200, 200); // lift off ground

        // point towards goal
        auton_chassis.moveToPoint(-20.85, -25.7, 500);
        auton_chassis.turnToHeading(270, 800);

        // move to goal while lifting lift
        lift.set_lift_height(2500, 2000);
        auton_chassis.moveToPoint(-36.5, -25.7, 1500);
        auton_chassis.moveToPoint(-37.5, -25.7, 1000, {.maxSpeed = 50});
        pros::delay(500);

        // drop pin&cup
        lift.set_lift_height(1500, 1000);
        pros::delay(500);
        lift.set_lift_state(0, true);

        // reverse & lower lift

        // drive to second pin&cup

        // pick up second pin&cup

        // point towards goal and lift lift

        // drive towards other goal

        // drop pin&cup
    }

    void liftpid_test() {
        pros::delay(2000);
        lift.set_lift_height(2500, 2500);
        pros::delay(2500);
        lift.set_lift_height(500, 2000);
    }
}