#include "vex.h"
#include "robot-config.h"
using namespace vex;

brain Brain;
competition Competition;
controller Con1 = controller(primary);
motor FL = motor(PORT19, ratio6_1, true);
motor FR = motor(PORT12, ratio6_1, false);
motor BL = motor(PORT8, ratio6_1, true);
motor BR = motor(PORT2, ratio6_1, false);
inertial inertial1 = inertial(PORT11);
motor fourBarL = motor(PORT18, ratio36_1, true);
motor fourBarR = motor(PORT13, ratio36_1, false);
motor claw = motor(PORT14, ratio18_1, false);
motor_group leftSide = motor_group(FL, BL);
motor_group rightSide = motor_group(FR, BR);
motor_group fourBar = motor_group(fourBarL, fourBarR);
//drivetrain eDrivetrain = drivetrain(leftSide, rightSide, 259.34, 320, 40, mm, 1);
double wheelDiameter = 0;
double gearRatio = 0;
double driveKP = 0.5;
double driveKI = 0;
double driveKD = 0.1;
double driveErrorThreshold = 0;
double target = 0;
double previousError = 0;
double integral = 0;
double averagePosition = 0;
double error = 0;
double derivative = 0;
double motorPower = 0;
double decNum = 1.5;
