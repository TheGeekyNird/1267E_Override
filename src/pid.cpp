#include "vex.h"
#include "main.h"
#include <math.h>
#include <stdlib.h>
using namespace vex;

//fix constants
double wheelDiameter = 3.25;
double gearRatio = 36 / 60;
double driveKP = 0.5;
double driveKI = 0;
double driveKD = 0.1;
double driveErrorThreshold = 0;


double inchesToDegrees(double inches) {
    return ((360 * inches) / (wheelDiameter * 3.141592653589793) * gearRatio);
}

void drivePID(double desiredInches) {

    leftSide.resetPosition();
    rightSide.resetPosition();

    double target = inchesToDegrees(desiredInches);
    double previousError = target;
    double integral = 0;

    while (true) {

        double averagePosition = ((leftSide.position(degrees) + rightSide.position(degrees)) / 2);
        double error = (target - averagePosition);
        integral += error;
        double derivative = (error - previousError);


        if (fabs(error) > 20) {
            integral = 0;
        }
        if (integral < -500) {
            integral = -500;
        }
        if (integral > 500) {
            integral = 500;
        }

        double motorPower = (driveKP * error + driveKI * integral + driveKD * derivative);
        leftSide.spin(forward, motorPower, percent);
        rightSide.spin(forward, motorPower, percent);
        
        if (fabs(error) < driveErrorThreshold) {
            break;
        }
    }
}