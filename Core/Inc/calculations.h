#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#include "bme.h"

#include <math.h>

double calculate_wet_bulb_temperature(bme_converted_data_s* converted_data);

#endif