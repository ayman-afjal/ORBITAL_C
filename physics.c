#include <math.h>
#include "physics.h"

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