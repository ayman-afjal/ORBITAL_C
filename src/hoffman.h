#ifndef HOFFMAN_H
#define HOFFMAN_H

#include "spacecraft.h"
#include "orbit.h"
#include "vector2.h"

typedef struct {
    double a;
    double del_v1;
    double del_v2;
    double TOF;
} h_burns;

void compute_hohmann_burns(const Spacecraft *ship, double mu, double r_target, h_burns *burns);

#endif
