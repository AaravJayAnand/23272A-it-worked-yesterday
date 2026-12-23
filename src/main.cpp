#include "main.h"
#include "devices.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "pros/motors.h"


void initialize() {
	pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors
    // print position to brain screen
    pros::Task screen_task([&]() {
        double x = 0;
        while (true) {
            // print robot location to the brain screen
			pros::lcd::clear_line(0);
			pros::lcd::clear_line(1);
			pros::lcd::clear_line(2);

            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // delay to save resources
            pros::delay(100);
        }
    });
    chassis.setPose(0, 0, 0);
    claw.set_value(false);
}

void disabled() {
	controller.clear();
	controller.print(0, 0, "controller disabled");
	double lift_temp = (lift.get_temperature(0) + lift.get_temperature(1)) / 2;
	controller.print(1, 0, "lift temperature %f", lift_temp);
	controller.print(2, 0, "current auto %s", routines.at(current_routine).name);
}

void competition_initialize() {}

void autonomous() {
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
    chassis.swingToHeading(-20, DriveSide::LEFT, 500, {.minSpeed=100}, true); // swing to hit toggle
    pros::delay(185); // wait to start toggle
    toggle.move(-90); // start toggle
    pros::delay(200); // wait for toggle to finish
    toggle.move(0); // stop toggle
    chassis.setPose(0, 0, 0); // reset current pose to make it easier to write auton (bot starts at an angle as seen by swing)
    chassis.swingToPoint(-7, -6, DriveSide::RIGHT, 600, {.minSpeed=90}, true); // swing towards alliance goal
    pros::delay(100);
    lift.move(70); // start bringing lift up
    pros::delay(500);
    lift.move(0); // stop lift
    chassis.moveToPoint(-2.25, -13, 800, {.minSpeed=60}, true); // move to goal
    pros::delay(500);
    lift.move(-120); // bring lift down
    pros::delay(350);
    lift.move(0); // stop lift
    roller.move(-40); // spin roller outward for easy release
    claw.set_value(true); // open claw (retract piston)
    pros::delay(300);
    chassis.moveToPoint(3, -13, 1000, {.forwards=false, .minSpeed=100}, false);
}

void opcontrol() {
	// pros::Task screen_task([&]() {
    //     while (true) {
    //         // print robot location to the brain screen
    //         pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
    //         pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
    //         pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
    //         // delay to save resources
    //         pros::delay(20);
    //     }
    // });
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	controller.rumble("...");
	teleop();
}
