#pragma once
#include "vex.h"
using namespace vex;

extern brain Brain;
extern competition Competition;
extern controller Con1;
extern motor FL;
extern motor FR;
extern motor BL;
extern motor BR;
extern inertial inertial1;
extern motor fourBarL;
extern motor fourBarR;
extern motor claw;
extern motor_group leftSide;
extern motor_group rightSide;
extern motor_group fourBar;
//extern drivetrain eDrivetrain;
extern double wheelDiameter;
extern double gearRatio;
extern double driveKP;
extern double driveKI;
extern double driveKD;
extern double driveErrorThreshold;
extern double target;
extern double previousError;
extern double integral;
extern double averagePosition;
extern double error;
extern double derivative;
extern double motorPower;
extern double decNum;
