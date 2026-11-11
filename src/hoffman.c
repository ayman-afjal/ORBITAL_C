#include "hoffman.h"
#include "spacecraft.h"
#include "vector2.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void compute_hohmann_burns(const Spacecraft *ship, double mu, double r_target, h_burns *burns) {
    double r_initial = magnitude(ship->position); 
    double v_initial = magnitude(ship->velocity);
    double a = (r_initial + r_target) / 2.0;

    burns->a = a;
    burns->del_v1 = sqrt(mu * (2.0 / r_initial - 1.0 / a)) - v_initial;
    burns->del_v2 = sqrt(mu / r_target) - sqrt(mu * (2.0 / r_target - 1.0 / a));
    burns->TOF = M_PI * sqrt((a * a * a) / mu);
}
