#include "vex.h"
#include "pid.h"
#include <math.h>
#include <stdlib.h>
using namespace vex;

brain Brain;
competition Competition;
controller Con1 = controller(primary);
motor FL = motor(PORT19, ratio6_1, true);
motor FR = motor(PORT12, ratio6_1, false);
motor BL = motor(PORT8, ratio6_1, true);
motor BR = motor(PORT2, ratio6_1, false);
inertial inertial1 = inertial(PORT11);
digital_in buttonSel = digital_in(Brain.ThreeWirePort.G);
motor fourBarL = motor(PORT18, ratio36_1, true);
motor fourBarR = motor(PORT13, ratio36_1, false);
motor claw = motor(PORT14, ratio18_1, false);
motor_group leftSide = motor_group(FL, BL);
motor_group rightSide = motor_group(FR, BR);
motor_group fourBar = motor_group(fourBarL, fourBarR);

int autonSelector; //Global instance... let's just say I forgot this for a minute...
int selectedAuton;

void usercontrol(void) {
    
    double decNum = 1.5;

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
    bool autonTog = 0;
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

    while (true) {
        if (buttonSel.value() && autonTog) {
            autonTog=0;
            autonSelector++;
            autonSelector%=2;
            Brain.Screen.clearScreen();
            Brain.Screen.setCursor(2,2);
            Brain.Screen.setFillColor(red);
            Brain.Screen.setFont(mono30);
            Brain.Screen.print("Auton: %d", autonSelector + 1);
        } else if (!buttonSel.value()) {
            autonTog=1;
        }

        if (Brain.Screen.PRESSED) {
            selectedAuton = autonSelector + 1;
            Brain.Screen.clearScreen();
            Brain.Screen.setCursor(2,2);
            Brain.Screen.setFont(mono30);
            Brain.Screen.setFillColor(green);
            Brain.Screen.print("Auton %d selected", selectedAuton);
            break;
        }
    }
}


void autonomous(void) {
    if (selectedAuton == 1) {
        drivePID(-2);
        repeat(2) {
            drivePID(2);
            drivePID(-2);
        }
    } else if (selectedAuton == 2) {
    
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
