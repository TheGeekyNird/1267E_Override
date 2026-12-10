#include "vex.h"
#include <math.h>
#include <stdlib.h>
#include "robot-config.h"
#include "pid.h"
using namespace vex;


void usercontrol(void) {
    while (true) {
        double spedL = Con1.Axis1.position();
        double spedR = Con1.Axis3.position();

        leftSide.spin(forward, (spedL + spedR) / decNum, percent);
        rightSide.spin(forward, (-spedR + spedL) / decNum, percent);

        //extend fourbar
        if (Con1.ButtonL1.pressing()) {
            fourBar.spin(forward, 50, percent);
        } else {
            fourBar.stop(hold);
        }

        //retract fourbar
        if (Con1.ButtonR1.pressing()) {
            fourBar.spin(reverse, 50, percent);
        } else {
            fourBar.stop(hold);
        }

        //extend claw
        if (Con1.ButtonX.pressing()) {
            claw.spin(forward, 50, percent);
        } else {
            claw.stop(hold);
        }

        //retract claw
        if (Con1.ButtonA.pressing()) {
            claw.spin(reverse, 50, percent);
        } else {
            claw.stop(hold);
        }


    }
}



void pre_auton(void) {
    inertial1.calibrate();
    while (inertial1.isCalibrating()) {
        wait(50, msec);
    }

    while (true) {
        if (Competition.isAutonomous() || Competition.isDriverControl()) {
            break;
        }
        wait(20, msec);
    }
}


void autonomous(void) {
    drivePID(4);
    waitUntil(drivePID_Status == 1);
    drivePID(-4);
}



int main() {
    Competition.autonomous(autonomous);
    Competition.drivercontrol(usercontrol);
    pre_auton();
    while (true) {
        wait(100, msec);
    }
}
