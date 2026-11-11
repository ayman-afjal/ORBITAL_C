#include "integrator.h"
#include "physics.h"
#include "vector2.h"

void integrate_(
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

static Spacecraft evaluate_derivative(
	Spacecraft state,
	double mu
) {
	Spacecraft derivative;

	derivative.position = state.velocity;

	gravitational_acceleration(
		state.position,
		mu,
		&derivative.velocity
	);

	return derivative;
}

static Spacecraft add_scaled(
	Spacecraft state,
	Spacecraft derivative,
	double scale
) {

	Spacecraft result;

	result.position = add(
		state.position,
		scalar_multiply(derivative.position, scale)
	);

	result.velocity = add(
		state.velocity,
		scalar_multiply(derivative.velocity, scale)
	);

	return result;
}

void integrate(
	Spacecraft *ship,
	double mu, 
	double dt
) {

	Spacecraft k1, k2, k3, k4;

	k1 = evaluate_derivative(*ship, mu);

	Spacecraft temp = add_scaled(*ship, k1, dt / 2.0);
	k2 = evaluate_derivative(temp, mu);

	temp = add_scaled(*ship, k2, dt / 2.0);
	k3 = evaluate_derivative(temp, mu);

	temp = add_scaled(*ship, k3, dt);
	k4 = evaluate_derivative(temp, mu);

	ship->position = add(
		ship->position,
		scalar_multiply(
			add( 
				add(k1.position, scalar_multiply(k2.position, 2.0)),
				add(scalar_multiply(k3.position, 2.0), k4.position)
			),
			dt / 6.0
		)
	);

	ship->velocity = add(
		ship->velocity,
		scalar_multiply(
			add(
				add(k1.velocity, scalar_multiply(k2.velocity, 2.0)),
				add(scalar_multiply(k3.velocity, 2.0), k4.velocity)
			),
			dt / 6.0
		)
	);
}
