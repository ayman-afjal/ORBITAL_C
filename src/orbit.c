#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "orbit.h"
#include "physics.h"

#define PI 3.14159265358979323846

int calculate_orbit(
	Spacecraft ship,
	double mu,
	double earth_radius,
	OrbitalElements *orbit
) {

	if (orbit == NULL || mu == 0.0 || earth_radius == 0.0) {
		return 0;
	}

    double E = calc_orbital_energy(ship.position, ship.velocity, mu);
    double a = calc_semi_major_axis(E, mu);
    double h = calc_angular_momentum(ship.position, ship.velocity);
    double e = calc_eccentricity(E, h, mu);
    double ap = calc_apoapsis(a, e);
    double pa = calc_periapsis(a, e);

    //double radius = sqrt(ship.position.x * ship.position.x + ship.position.y * ship.position.y);
    double orbital_period = 2 * PI * sqrt(pow(a, 3) / mu);

    double periapsis_altitude = pa - earth_radius;
    double apoapsis_altitude = ap - earth_radius;

    if (E >= 0.0) {
    	return 0;
    }

    if (e >= 1) {
    	return 0;
    }

    orbit->specific_energy = E;
    orbit->angular_momentum = h;
    orbit->semi_major_axis = a;
    orbit->eccentricity = e;

    orbit->periapsis_radius = pa;
    orbit->apoapsis_radius = ap;

    orbit->periapsis_altitude = periapsis_altitude;
    orbit->apoapsis_altitude = apoapsis_altitude;	

    orbit->orbital_period = orbital_period;

    if (e == 0) {
        strcpy(orbit->orbit_type, "circular");
    } 
    else if (e == 1) {
        strcpy(orbit->orbit_type, "parabola");
    }
    else if (e > 0 && e < 1) {
        strcpy(orbit->orbit_type, "ellipse");
    }
    else if (e > 1) {
        strcpy(orbit->orbit_type, "hyperbola");
    }
    return 1;

}

double calculate_phase_angle(
    double mu,
    double r_target,
    double transfer_time
) {
    if (mu <= 0.0 || r_target <= 0.0) {
        return NAN;
    }

    double target_angular_velocity =
        sqrt(mu / (r_target * r_target * r_target));

    return M_PI - target_angular_velocity * transfer_time;
}

