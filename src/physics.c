#include <math.h>
#include "physics.h"
#include "vector2.h"

int gravitational_acceleration(Vector2 position, double mu, Vector2 *acceleration) {

    double r_squared = (position.x * position.x + position.y * position.y);

    if (r_squared <= 0.0 || mu <= 0.0) {
        return 0;
    }

    double r = sqrt(r_squared);

    double factor = -mu / (r_squared * r);

    acceleration->x = factor * position.x;
    acceleration->y = factor * position.y;

    return 1; 
}

double calc_orbital_energy(Vector2 position, Vector2 velocity, double mu) {
    double v = magnitude(velocity);
    double r = magnitude(position);

    return (v * v / 2.0) - (mu / r);
}

double calc_semi_major_axis(double orbital_energy, double mu) {
    return -mu / (2.0 * orbital_energy);
}

double calc_angular_momentum(Vector2 position, Vector2 velocity) {
	return cross(position, velocity);
}

double calc_angular_velocity(Vector2 position, double mu) {
    double r = magnitude(position);

    return sqrt(mu / (r*r*r));
}

double calc_circular_velocity(Vector2 position, double mu) {
    return sqrt(mu / magnitude(position));
}

double calc_eccentricity(double energy, double h, double mu) {
    // Eccentricity formula using energy and angular momentum
    return sqrt(1.0 + (2.0 * energy * h * h) / (mu * mu));
}

double calc_apoapsis(double a, double e) {
	return a*(1 + e);
}

double calc_periapsis(double a, double e) {
	return a*(1 - e);
}

double calc_orbital_period(double a, double mu) {
	return 2*(3.1416)*sqrt(a*a*a / mu);
}

