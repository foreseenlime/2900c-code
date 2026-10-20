#pragma once

// ports:

    // drivetrain ports
        #define LEFTFRONT 1
        #define LEFTBACK 2

        #define RIGHTFRONT -3
        #define RIGHTBACK -5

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
        #define IMU 10
        #define HORIZONTAL 9
        #define VERTICAL 8

    // rotation sensor offsets (unit in inches)
        #define HORIZONTAL_OFFSET 1.496
        #define VERTICAL_OFFSET 4.6

    // drivetrain (unit in inches)
        // #define TRACKWIDTH 18 // needs measuring
        // #define WHEELBASE 18 // needs measuring
        #define BASEWIDTH 17.5
        #define BASELENGTH 17.5
        #define BASE_CIRCUM 4
        #define TRACKER_CIRCUM 2

    // pid
        // movement
            #define KP 80
            #define KI 0.0
            #define KD 950
            #define MAX_INTEGRAL 0.0

        // turning
            #define KP_TURN 120
            #define KD_TURN 0.0        

// controls:

    // drive
        #define FORWARD ANALOG_LEFT_X
        #define TURN ANALOG_RIGHT_X
        #define STRAFE ANALOG_LEFT_Y

        #define DRIVEHOLD DIGITAL_Y
        #define DRIVECOAST DIGITAL_B

        #define TAREHEAD DIGITAL_LEFT
        #define IMURESET DIGITAL_UP

    // dr4b
        #define LIFTDOWN DIGITAL_R1
        #define LIFTUP DIGITAL_R2

    // claw
        #define CLAWCLOSE DIGITAL_L2
        #define CLAWOPEN DIGITAL_L1

        #define CLAWDOWN DIGITAL_DOWN
        #define CLAWUP DIGITAL_RIGHT