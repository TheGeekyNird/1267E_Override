# 1267E Override

This is the Official 1267E Override robot code written in C++ with VEXcode. It contains competition callbacks, drivetrain control, an inertial
sensor setup, and mechanisms for a four-bar and claw.

## Project journey

The project has moved through several programming environments as it evolved:

1. It started in PROS.
2. It transitioned to VEXcode.
3. Development then moved to a custom block-based version of VEXcode.
4. The project has now returned to VEXcode and its C++ workflow.

## Robot configuration

The current configuration defines a four-motor drivetrain, a primary
controller, an inertial sensor, a two-motor four-bar, and a claw motor.

| Device | V5 port |
| --- | --- |
| Front-left drive motor | 19 |
| Front-right drive motor | 12 |
| Back-left drive motor | 8 |
| Back-right drive motor | 2 |
| Inertial sensor | 11 |
| Four-bar motors | 18 and 13 |
| Claw motor | 14 |

## Current program behavior

- `pre_auton` calibrates the inertial sensor before the match.
- `autonomous` is currently only there to test and debug the PID drive loop. A full autonomous program will be built soon.
- `usercontrol` currently uses controller Axis 3 for forward/reverse and Axis 1 for
  turning — later will use both x/y-axises on both sticks for ease. The L1 and R1 buttons move the four-bar in opposite directions.

The PID routine is experimental: its wheel measurements and gains are
initialized to zero, and its control loop still needs completion. Do not rely
on autonomous behavior until it is implemented, calibrated, and tested on the
robot. The claw motor is configured but does not yet have a driver-control
button mapping.

## Repository layout

- `src/` contains the VEXcode-style C++ control and robot configuration code,
  including the autonomous, driver-control, and PID routines.
- `include/` contains the project headers.
- `vex/` contains the VEX V5 make rules and SDK setup.
- `.vscode/` contains editor and VEX project settings.
- `build/` contains generated build outputs.

## Building

The project is configured for the VEX V5 toolchain. Its `makefile` uses the
rules in `vex/` and expects `clang` and the ARM embedded toolchain to be
available. The SDK path defaults to `$HOME/sdk`; the make variable `T` can be
used to provide a different SDK location. Build outputs are written to `build/`.

Always inspect and test program changes on the robot in a safe area before
competition use.
