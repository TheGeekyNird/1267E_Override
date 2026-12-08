#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "v5.h"
#include "v5_vcs.h"

extern vex::motor_group leftSide;
extern vex::motor_group rightSide;
extern vex::inertial inertial1;
extern vex::brain Brain;
extern vex::motor fourBarL;
extern vex::motor fourBarR;


#define waitUntil(condition)                                                   \
  do {                                                                         \
    wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)