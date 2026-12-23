#pragma once
#include "main.h"
#include "pros/misc.h"

/* quick reference of controls 
* drive - split arcade: left throttle
* R1: lift up
* R2: lift down
* L2: toggle claw roller
* A: claw open/close
* L1: move all toggles
*/

// drive curve and constants //
double a = 1.8;

double norm = 127/pow(127, a);

double sign(double x) {
	return x / abs(x);
}

double curve(double n) { // exponential curve
	double x = abs(n);
	if (x > 5) {
		return pow(x, a) * norm * sign(n);
	} else {
		return 0;
	}
}

// actual teleop loop
void teleop() {
	double roller_state = 0;
	bool claw_closed = false;

	while (true) {
		// // print robot location to the brain screen
		// pros::lcd::clear_line(0);
		// pros::lcd::clear_line(1);
		// pros::lcd::clear_line(2);
		
		// pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
		// pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
		// pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading

		// drive //
		double throttle = curve(controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y));
		double direction = curve(controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));

		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
			throttle = throttle / 4;
		}

		if (roller_state < 0) {
			roller_state += 0.05;
			throttle -= 100;
		}

		chassis.arcade(throttle, direction);

		// lift //
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			lift.move(127);
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			lift.move(-80);
		} else {
			lift.move(0);
		}
		
		// claw //
		if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
			if (roller_state == 0) {
				roller_state = 1;
			} else {
				roller_state = 0;
			}
		} if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
			claw.set_value(claw_closed);
			claw_closed = !claw_closed;
			controller.print(0, 0, "%i", claw_closed);
			if (claw_closed) {
				roller_state = 0;
			} else {
				roller_state = -1;
			}
		}
		roller.move(roller_state * 127);

		// toggle //
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			toggle.move(-60);
		} else {
			toggle.move(0);
		}

		pros::delay(10);
	}
}
