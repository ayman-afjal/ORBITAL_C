#ifndef SPACECRAFT_H
#define SPACECRAFT_H
#include "vector2.h"

typedef struct {
	Vector2 position; // dx/dt, dy/dt 
	Vector2 velocity; // dvx/dt, dvy/dt
} Spacecraft;

#endif

