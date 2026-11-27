#include "main.h"

namespace autons {
// // keeping this cause its good for reference 
//     void drive_move(char direction, double speed) {
//         switch(direction) {
//             case 'F':
//                 drivetrain.set_drive_state(speed, speed, speed, speed);
//                 break;
//             case 'B':
//                 drivetrain.set_drive_state(-speed, -speed, -speed, -speed);
//                 break;
//             case 'L':
//                 drivetrain.set_drive_state(-speed, speed, speed, -speed);
//                 break;
//             case 'R':
//                 drivetrain.set_drive_state(speed, -speed, -speed, speed);
//                 break;
//         }
//     }

    void hardcoded_toggleonly() {
        drivetrain.set_drive_state(Motor_Inputs{100, -100, -100, 100});
        pros::delay(250);
        drivetrain.set_drive_state(Motor_Inputs{0, 0, 0, 0});
        pros::delay(100);
        drivetrain.set_drive_state(Motor_Inputs{-100, 100, 100, -100});
        pros::delay(500);
        drivetrain.set_drive_state(Motor_Inputs{0, 0, 0, 0});
    }

    void right_toggle_preload() {
        // drive away from wall
        pid.move_to_pose(Pose{-5, 0, 0}, 5000);

        // // move towards goal
        // pid.move_to_pose(Pose{14, 11, 0}, 2000);

        // // drive into goal
        // pid.move_to_pose(Pose{14, 16, 0}, 1000);

        // // // lift lift and release claw
        // // lift.set_lift_state(100, 0, 0);
    }

    void pid_move_test() {
        pid.move_to_pose(Pose{0, 10, 0}, 1500);
    }

    void pid_turn_test() {
        pid.move_to_pose(Pose{0, 0, (0.5 * M_PI)}, 500000000);
    }
}