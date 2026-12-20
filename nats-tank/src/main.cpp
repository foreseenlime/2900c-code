#include "main.h"

subsystems::Drivetrain drivetrain(
	LEFT_1_PORT, LEFT_2_PORT,
	RIGHT_1_PORT, RIGHT_2_PORT,
	IMU_PORT,
	HORIZONTAL_PORT, VERTICAL_PORT
);

// constructing dr4b
subsystems::Lift lift(
	LIFT_1_PORT, LIFT_2_PORT,
	CLAW_PISTON
);

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	// calibrate imu and wait
	drivetrain.imu.reset();
	while(drivetrain.imu.is_calibrating()){pros::delay(10);}

	// calibrate chassis
	auton_chassis.calibrate(false);

	Controller.clear();
	Console.focus();

	// odom & lift encoder printing thread
	pros::Task printpos(print_odom);

	// lift control thread for auton and maybe opcontrol
	// using a lambda since lift_task is a member function and tasks doesnt like that
	pros::Task lift_task([] {lift.lift_task();});
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	autons::driverside_midyellows();
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
	Controller.clear();

	while (true) {
		// drive control functions
		drivetrain.drive_functions();
		lift.driver_functions();

		// Console.printf(
		// 	"X: %f\nY: %f\nTheta: %f",
		// 	auton_chassis.getPose().x,
		// 	auton_chassis.getPose().y,
		// 	auton_chassis.getPose().theta
		// );

		// arcade controls for tori
		// get joystick positions
        int leftY = Controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = Controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        // move the chassis with arcade controls
        auton_chassis.arcade(leftY, // throttle
                       rightX, // steer
                       false, // enable drive curves
                       0.75 // slightly prioritize steering
        );

		pros::delay(20); // dont remove
	}
}