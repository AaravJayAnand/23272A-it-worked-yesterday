#pragma once
#include "main.h"

// Drivetrain Motors //
pros::Motor front_left(1, pros::v5::MotorGears::blue);
pros::Motor front_right(-10, pros::v5::MotorGears::blue);
pros::Motor back_left(-11, pros::v5::MotorGears::blue);
pros::Motor back_right(20, pros::v5::MotorGears::blue);

pros::MotorGroup left({1, -11});
pros::MotorGroup right({-10, -20});

// Lift Motor Group //
pros::MotorGroup lift({15, -16}, pros::v5::MotorGears::red);

// Toggles //
pros::Motor left_toggle(2, pros::v5::MotorGears::rpm_200); // half motor
pros::Motor right_toggle(8, pros::v5::MotorGears::rpm_200); // half motor
pros::Motor back_toggle(13, pros::v5::MotorGears::rpm_200); // half motor

// Claw //
pros::Motor roller(18, pros::v5::MotorGears::rpm_200); // half motor
pros::adi::DigitalOut claw('A', true); // starts off closed (piston extended)

// Chassis //
// TODO: add proper tracker offsets, measure reversal, etc;

lemlib::Drivetrain drivetrain(&left, &right, 13.5, lemlib::Omniwheel::NEW_325, 360, 2);

pros::Imu imu(7);
pros::Rotation horizontal_sensor(8);
pros::Rotation vertical_sensor(9);

lemlib::TrackingWheel horizontal_tracker(&horizontal_sensor, lemlib::Omniwheel::NEW_2, 2, 1);
lemlib::TrackingWheel vertical_tracker(&vertical_sensor, lemlib::Omniwheel::NEW_2, 2, 1);
lemlib::OdomSensors odometry(&vertical_tracker, nullptr, &horizontal_tracker, nullptr, &imu); 

lemlib::ControllerSettings lateral_controller(10, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              3, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in inches
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in inches
                                              500, // large error range timeout, in milliseconds
                                              20 // maximum acceleration (slew)
);

lemlib::ControllerSettings angular_controller(2, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              10, // derivative gain (kD)
                                              3, // anti windup
                                              1, // small error range, in degrees
                                              100, // small error range timeout, in milliseconds
                                              3, // large error range, in degrees
                                              500, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

lemlib::Chassis chassis(drivetrain, lateral_controller, angular_controller, odometry); 
