#ifndef ORBIT_H
#define ORBIT_H
#include "spacecraft.h"

typedef struct {
    double specific_energy;
    double angular_momentum;
    double semi_major_axis;
    double eccentricity;

    double periapsis_radius;
    double apoapsis_radius;

    double periapsis_altitude;
    double apoapsis_altitude;

    double orbital_period;

    char orbit_type[50];
} OrbitalElements;

int calculate_orbit(
	Spacecraft ship,
	double mu,
	double earth_radius,
	OrbitalElements *orbit
);

double calculate_phase_angle(
    double mu,
    double r_target,
    double transfer_time
);

#endif
