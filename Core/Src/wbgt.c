#include "wbgt.h"
#include <math.h>

double wbgt_estimate(int32_t temperature, uint32_t humidity, uint32_t pressure) {
	if (humidity > 10000U || pressure < 30000U || pressure > 120000U || temperature < -4000 || temperature > 8500) {
		return NAN;
	}

	// Convert units
	double t = temperature / 100.0;
	double rh = humidity / 10000.0;
	double p = pressure / 1000.0;

	// Saturation and APV (kPa)
	double es = 0.6108 * exp((17.27 * t) / (t + 237.3));
	double e = rh * es;

	// Psychrometric coefficient
	double gamma = 0.000662 * p;

	// Estimate WBT using binary search
	double low = -60.0;
	double high = t;

	for (uint8_t i = 0; i < 12U; i++) {
		double tw = (low + high) / 2.0;
		double ew = 0.6108 * exp((17.27 * tw) / (tw + 237.3));
		double estimate = ew - gamma * (t - tw);
		if (estimate > e) {
			high = tw;
		} else {
			low = tw;
		}
	}

	double tw = (low + high) / 2.0;

	// Assume negligible radiant heating (important)
	double wgbt_est = 0.7 * tw + 0.3 * t;

	return 0.7 * tw + 0.3 * t;
}
