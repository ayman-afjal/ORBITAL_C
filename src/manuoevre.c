#include "spacecraft.h"
#include "manuoevre.h"
#include "vector2.h"

void apply_impulsive_burn(Spacecraft *ship, BurnDirection direction, double delta_v) {
	Vector2 burn = {0.0, 0.0};

	if (direction == BURN_PROGRADE) {
		burn = normalize(ship->velocity);
	}
	else if (direction == BURN_RETROGRADE) {
		Vector2 n = normalize(ship->velocity);
		burn = (Vector2){-n.x, -n.y};
	}
	else if (direction == BURN_RADIAL_OUT) {
		burn = normalize(ship->position);
	}
	else if (direction == BURN_RADIAL_IN) {
		Vector2 n = normalize(ship->position);
		burn = (Vector2){-n.x, -n.y};
	}

	ship->velocity.x += burn.x * delta_v;
	ship->velocity.y += burn.y * delta_v;
}
