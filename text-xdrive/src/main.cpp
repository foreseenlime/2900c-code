#include "main.h"

// constructing dirvetrain
subsystems::Drivetrain drivetrain(
	LEFTFRONT,
	LEFTBACK,
	RIGHTFRONT,
	RIGHTBACK,
	IMU,
	HORIZONTAL,
	VERTICAL
);

// pid class
PID pid(
	KP, KI, KD,
	KP_TURN, KD_TURN,
	MAX_INTEGRAL
);

// // instantiate odom, chassis, gainschedular, obstaclemanager
// hololib::ChassisConfig chassis_config = {
// 	.drivetrainWidth = BASEWIDTH, .drivetrainLength = BASELENGTH,
// 	.wheelDiameter = BASE_CIRCUM, .gearRatio = 1};
// hololib::EncoderEKFOdometry odom(
// 	drivetrain.left_front, drivetrain.right_front, // front motors
// 	drivetrain.left_back, drivetrain.right_back, // back motors
// 	drivetrain.imu, chassis_config // imu and config
// );
// hololib::Chassis chassis(
// 	drivetrain.left_front, drivetrain.right_front, // front motors
// 	drivetrain.left_back, drivetrain.right_back, // back motors
// 	drivetrain.imu, odom // imu and odom
// );
// hololib::GainScheduler x_sched = hololib::GainScheduler();
// hololib::GainScheduler y_sched = hololib::GainScheduler();
// hololib::GainScheduler theta_sched = hololib::GainScheduler();
// hololib::ObstacleManager obstacles = hololib::ObstacleManager();

// constructing dr4b
subsystems::Lift lift(
	LIFTLEFT,
	LIFTRIGHT,
	LIFTENCODERTOP,
	LIFTENCODERBOTTOM,
	CLAW_PISTON,
	WRIST_MOTOR
);

// toggle solanoid
pros::adi::Pneumatics toggle(TOGGLE, true);

// rd::Selector selector({});

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	drivetrain.imu.reset();
	pros::delay(2000);
	lift.set_lift_state(0, 0, 0);
	toggle.set_value(true);
	// odom task needs starting here so its ready for autons
	pros::Task odometry(Odom::run_odometry);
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
	toggle.set_value(false);
	pros::delay(500); // delay so toggles will fully deploy

	autons::right_toggle_preload();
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
	toggle.set_value(false);
	

	while (true) {
		// get charge and print to controller
		double charge = pros::battery::get_capacity();
		Controller.print(0, 0, "Charge: %.0lf%%", charge);
		Controller.clear();
		pros::delay(20);

		// drive functions
		drivetrain.drive_functions();

		// lift drive functions
		lift.lift_functions();

		pros::delay(20);
	}
}