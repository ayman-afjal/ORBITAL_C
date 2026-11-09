#include <math.h>
#include "orbit.h"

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

    double E = calc_orbital_energy(ship.position, ship.velocity, EARTH_MU);
    double a = calc_semi_major_axis(E, mu);
    double h = calc_angular_momentum(ship.position, ship.velocity);
    double e = calc_eccentricity(E, h, mu);
    double ap = calc_apoapsis(a, e);
    double pa = calc_periapsis(a, e);

    double radius = sqrt(ship.position.x * ship.position.x + ship.position.y * ship.position.y);
    double orbital_period = 2 * PI * sqrt(pow(a, 3) / mu);

    double periapsis_altitude = earth_radius - pa;
    double apoapsis_altitude = earth_radius - ap;

    if (E >= 0.0) {
    	return 0;
    }

    if (e >= 1) {
    	return 0;
    }

    orbit->specific_enegry = E;
    orbit->angular_momentum = h;
    orbit->semi_major_axis = a;
    orbit->eccentricity = e;

    orbit->periapsis_radius = pa;
    orbit->apoapsis_radius = ap;

    orbit->periapsis_radius = periapsis_radius;
    orbit->apoapsis_radius = apoapsis_radius;	

    orbit->orbital_period = orbital_period;

    return 1;

}