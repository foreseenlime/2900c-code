#pragma once

// ports:

    // drivetrain ports
        #define LEFT_1_PORT -1
        #define LEFT_2_PORT -2

        #define RIGHT_1_PORT 3
        #define RIGHT_2_PORT 5

    // dr4b ports
        #define LIFTLEFT 19
        #define LIFTRIGHT -18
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
        #define HORIZONTAL_OFFSET -2.756
        #define VERTICAL_OFFSET 0

    // drivetrain constants
        #define TRACKWIDTH 12.677 // inches
        #define DRIVE_DIAM lemlib::Omniwheel::OLD_325
        #define TRACKER_DIAM lemlib::Omniwheel::NEW_2
        #define DRIVE_RPM 360
        #define HORIZONTAL_DRIFT 2

// controls:

    // drive
        #define ANALOG_SCALE 1

    // dr4b
        #define LIFTDOWN DIGITAL_R1
        #define LIFTUP DIGITAL_R2

    // claw
        #define CLAWCLOSE DIGITAL_L2
        #define CLAWOPEN DIGITAL_L1

        #define CLAWDOWN DIGITAL_DOWN
        #define CLAWUP DIGITAL_RIGHT

// im just dumping all the pid constants here just so they are in one place
// pid:

    // linear
        #define LIN_KP 0
        #define LIN_KI 0
        #define LIN_KD 0

        #define LIN_ANTI_WINDUP 0

        #define LIN_SMALL_ERROR 0
        #define LIN_SMALL_TIMEOUT 0

        #define LIN_LARGE_ERROR 0
        #define LIN_LARGE_TIMEOUT 0

        #define LIN_SLEW 0 // slew = max acceleration (idk unit)

    // angular
        #define ANG_KP 0
        #define ANG_KI 0
        #define ANG_KD 0

        #define ANG_ANTI_WINDUP 0

        #define ANG_SMALL_ERROR 0
        #define ANG_SMALL_TIMEOUT 0

        #define ANG_LARGE_ERROR 0
        #define ANG_LARGE_TIMEOUT 0

        #define ANG_SLEW 0 // slew = max acceleration (idk unit)