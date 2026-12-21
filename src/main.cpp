#include "main.h"
#include "devices.hpp"
#include "pros/motors.h"


void initialize() {
	// pros::lcd::initialize();

	// pros::lcd::register_btn1_cb(switch_auto); // Add mapping for auto select
}

void disabled() {
	controller.clear();
	controller.print(0, 0, "controller disabled");
	double lift_temp = (lift.get_temperature(0) + lift.get_temperature(1)) / 2;
	controller.print(1, 0, "lift temperature %d", lift_temp);
	controller.print(2, 0, "current auto %s", routines.at(current_routine).name);
}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	controller.rumble("...");
	teleop();
}
