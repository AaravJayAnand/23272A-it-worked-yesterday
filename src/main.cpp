#include "main.h"
#include "devices.hpp"
#include "lemlib/chassis/chassis.hpp"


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
    chassis.setPose(0, 0, 0);
    chassis.swingToHeading(-45, DriveSide::LEFT, 1000, {}, true);
    pros::delay(500);
    toggle.move(-90);
    pros::delay(200);
}

void opcontrol() {
    autonomous();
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
