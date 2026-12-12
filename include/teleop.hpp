#pragma once
#include "main.h"

/* quick reference of controls 
* drive - split arcade: left throttle
* R1: lift up
* R2: lift down
* L2: toggle claw roller
* A: claw open/close
* L1: move all toggles
*/

// drive curve and constants //
double a = 5.8;
double b = 44;
double c = 0.86;

double norm = pow(127, a) / pow(127, a-1) + (b * sqrt(atan(abs(c * std::numbers::pi))));

double curve(double x) {
	return (pow(x, a) / pow(127, a-1) + (b * sqrt(atan(abs(c * std::numbers::pi * x / 127))))) * norm;
}

// actual teleop loop
void teleop() {
	bool roller_state = true;
	bool claw_closed = false;
	while (true) {
		// drive //
		double throttle = curve(controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y));
		double direction = curve(controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));
		chassis.arcade(throttle, direction);

		// lift //
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			lift.move(60);
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			lift.move(-20);
		} else {
			lift.move(30);
		}
		
		// claw //
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			roller_state = !roller_state;
		} if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
			claw.set_value(claw_closed);
			claw_closed = !claw_closed;
		}
		roller.move(roller_state * 40);

		// toggle //
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			toggles.move(80);
		}
		pros::delay(10);
	}
}
