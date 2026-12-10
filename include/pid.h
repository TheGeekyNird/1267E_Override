#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "v5.h"
#include "v5_vcs.h"

#pragma once
void drivePID(double desiredInches);
void turnPID(double desiredDegrees);
void fourBarPID(double desiredInches);
bool drivePID_Status;