#include "integrator.h"
#include "physics.h"
#include "vector2.h"

void integrate(
	Spacecraft *ship,
	double mu,
	double dt
) {
	Vector2 a;

	gravitational_acceleration(ship->position, mu, &a);

	ship -> velocity.x += a.x * dt;
	ship -> velocity.y += a.y * dt;

	ship->position.x += ship->velocity.x * dt;
	ship->position.y += ship->velocity.y * dt;	
}