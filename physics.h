#ifndef PHYSICS_H
#define PHYSICS_H

#include "vector2.h"

int gravitational_acceleration(Vector2 position, double mu, Vector2 *acceleration);
double calc_orbital_engergy(Vector2 position, Vector2 velocity, double mu);
double calc_semi_major_axis(double orbital_energy, double mu);
double calc_angular_momentum(Vector2 position, Vector2 velocity);
double calc_ecentricity(Vector2 velocity, double h, double mu);
double calc_periapsis(double a, double e);
double calc_apoapsis(double a, double e);
double calc_orbital_period(double a, double mu);

#endif