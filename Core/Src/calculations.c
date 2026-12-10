#include "calculations.h"

/* Note that the wet_bulb calculation code was AI-generated. It was a formula I found online. */

#include <math.h>
#include <stdio.h>

// Saturation vapor pressure in hPa using the Magnus formula (T in Celsius)
static double saturation_vapor_pressure(double T) {
    return 6.112 * exp((17.67 * T) / (T + 243.5));
}

// Calculates Wet-Bulb Temperature in Celsius
// T_c: Air temperature in Celsius
// rh: Relative humidity in percent (0.0 to 100.0)
// pressure_pa: Atmospheric pressure in Pascals
static double calculate_wet_bulb(double T_c, double rh, double pressure_pa) {
    double P_hpa = pressure_pa / 100.0;
    double e_actual = (rh / 100.0) * saturation_vapor_pressure(T_c);

    // Wet-bulb temperature is always between frost/dew point and air temperature
    double low = -60.0;
    double high = T_c;
    double mid = T_c;

    // Bisection method (50 iterations achieves precision better than 1e-12 °C)
    for (int i = 0; i < 50; i++) {
        mid = 0.5 * (low + high);
        double e_s_mid = saturation_vapor_pressure(mid);

        // Psychrometric equation: f(Tw) = e_s(Tw) - gamma * P * (T - Tw) - e_actual
        double f_mid = e_s_mid - 0.00066 * (1.0 + 0.00115 * mid) * P_hpa * (T_c - mid) - e_actual;

        if (f_mid > 0.0) {
            high = mid; // Guess is too high
        } else {
            low = mid;  // Guess is too low
        }
    }

    return mid;
}

double calculate_wet_bulb_temperature(bme_converted_data_s* converted_data) {
    return calculate_wet_bulb((converted_data->temp_celcius / 100.0), 
        (converted_data->humid_percent / 1000.0), converted_data->pressure_pascals);
}