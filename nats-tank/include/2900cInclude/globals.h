#pragma once
#include "main.h"

// ports:

    // drivetrain ports
        #define LEFT_1_PORT -1
        #define LEFT_2_PORT -2

        #define RIGHT_1_PORT 3
        #define RIGHT_2_PORT 5

    // dr4b ports
        #define LIFT_1_PORT 19
        #define LIFT_2_PORT -18
        #define LIFTENCODERTOP 'G'
        #define LIFTENCODERBOTTOM 'H'

    // claw ports
        #define CLAW_MOTOR 11
        #define WRIST_MOTOR 12

    // toggle port
        #define TOGGLE 'A'
        #define CLAW_PISTON 'B'

// odom:

    // ports:
        #define IMU_PORT 10
        #define HORIZONTAL_PORT 9
        #define VERTICAL_PORT -8

    // offsets (in inches)
        #define HORIZONTAL_OFFSET -0.82677
        #define VERTICAL_OFFSET 0

    // drivetrain constants
        #define TRACKWIDTH 12.677 // inches
        #define DRIVE_DIAM lemlib::Omniwheel::OLD_325
        #define TRACKER_DIAM lemlib::Omniwheel::NEW_2
        #define DRIVE_RPM 360
        #define HORIZONTAL_DRIFT 8

// controls:

    // drive
        #define ANALOG_SCALE 0.75
        #define DEADZONE 7

        #define DRIVEHOLD DIGITAL_Y
        #define DRIVECOAST DIGITAL_B

        #define TOGGLETANK DIGITAL_X

    // dr4b
        #define LIFT_DOWN DIGITAL_R2
        #define LIFT_UP DIGITAL_R1

        #define LIFT_SCHEME DIGITAL_DOWN

    // claw
        #define CLAW_TOGGLE DIGITAL_L1

// im just dumping all the pid constants here just so they are in one place
// pid:

    // linear
        #define LIN_KP 30
        #define LIN_KI 0
        #define LIN_KD 160

        #define LIN_ANTI_WINDUP 3

        #define LIN_SMALL_ERROR 1
        #define LIN_SMALL_TIMEOUT 100

        #define LIN_LARGE_ERROR 3
        #define LIN_LARGE_TIMEOUT 500

        #define LIN_SLEW 20 // maybe need tuning

    // angular
        #define ANG_KP 8
        #define ANG_KI 0
        #define ANG_KD 60

        #define ANG_ANTI_WINDUP 3

        #define ANG_SMALL_ERROR 1
        #define ANG_SMALL_TIMEOUT 100

        #define ANG_LARGE_ERROR 3
        #define ANG_LARGE_TIMEOUT 500

        #define ANG_SLEW 0 // we dont give a shit about this

    // lift
        #define LIFT_KP 50
        #define LIFT_KI 0
        #define LIFT_KD 0

        #define LIFT_MAX_INT 0 // clarification: max integral
        #define LIFT_DEADZONE 10.0

        // preset heights
            #define LIFT_L0 0.0
            #define LIFT_L1 565.0
            #define LIFT_L2 955.0 // its probably better to have each 
            #define LIFT_L3 1285.0 // height dependent on the previous one since 
            #define LIFT_L4 0 // they will presumably be consistent spacing between
            #define LIFT_L5 0 // but idk thatll need testing once everything is on