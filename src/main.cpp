#include "vex.h"
#include <math.h>
#include <stdlib.h>
#include "robot-config.h"
#include "pid.h"
using namespace vex;

void pre_auton(void) {
    inertial1.calibrate();
    while (inertial1.isCalibrating()) {
        wait(50, msec);
    }
}

void autonomous(void) {
    if ((0 == 0)) {
        drivePID(36);
    } else {
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
        eDrivetrain.driveFor(forward, 200, mm, true);
        eDrivetrain.turnFor(right, 90, degrees, true);
    }
}

void usercontrol(void) {
    while (true) {
        if ((Con1.Axis3.position() > 0)) {
            eDrivetrain.drive(forward, 50, percent);
        } else {
            if ((Con1.Axis3.position() < 0)) {
                eDrivetrain.drive(reverse, 50, percent);
            } else {
                eDrivetrain.stop(hold);
            }
        }
        if ((Con1.Axis1.position() > 0)) {
            eDrivetrain.turn(right, 50, percent);
        } else {
            if ((Con1.Axis1.position() < 0)) {
                eDrivetrain.turn(left, 50, percent);
            } else {
                eDrivetrain.stop(hold);
            }
        }
        if (Con1.ButtonL1.pressing()) {
            fourBar.spin(forward, 50, percent);
        } else {
            fourBar.stop(hold);
        }
        if (Con1.ButtonR1.pressing()) {
            fourBar.spin(reverse, 50, percent);
        } else {
            fourBar.stop(hold);
        }
    }
}

int main() {
    Competition.autonomous(autonomous);
    Competition.drivercontrol(usercontrol);
    pre_auton();
    while (true) {
        wait(100, msec);
    }
}
