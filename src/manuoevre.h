#ifndef MANUOEVURE_H
#define MANUOEVURE_H
#include "spacecraft.h"

typedef enum {
	BURN_PROGRADE,
	BURN_RETROGRADE,
	BURN_RADIAL_IN,
	BURN_RADIAL_OUT
} BurnDirection;

void apply_impulsive_burn(
	Spacecraft *ship,
	BurnDirection direction,
	double delta_v
);

#endif
