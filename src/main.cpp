#include "main.h"

pros::Motor left_motor_top(1);
pros::Motor left_motor_mid(2);
pros::Motor left_motor_low(11);

pros::Motor right_motor_top(9);
pros::Motor right_motor_mid(10);
pros::Motor right_motor_low(20);

pros::Motor intake_left(3);
pros::Motor intake_right(8);

void initialize()
{
	pros::lcd::initialize();
	while (true)
	{
		pros::lcd::set_text(0, "Battery: " + std::to_string(std::round(pros::battery::get_temperature() * 100) / 100) + " C");
		
		double averageDriveTemp =
			(left_motor_top.get_temperature() +
			 left_motor_mid.get_temperature() +
			 left_motor_low.get_temperature() +
			 right_motor_top.get_temperature() +
			 right_motor_mid.get_temperature() +
			 right_motor_low.get_temperature()) /
			6.0;

		pros::lcd::set_text(2, "Drive: " + std::to_string(std::round(averageDriveTemp * 100) / 100) + " C");

		pros::lcd::set_text(4, "Intake: " +
								   std::to_string(std::round(intake_left.get_temperature() * 100) / 100) + " C" +" / " +
								   std::to_string(std::round(intake_right.get_temperature() * 100) / 100) + " C");

		pros::delay(250); // update 4 times per second
	}
}