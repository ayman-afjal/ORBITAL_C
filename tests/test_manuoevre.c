
#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "../src/spacecraft.h"
#include "../src/manuoevre.h"
#include "../src/vector2.h"

#define EPSILON 1e-9

void assert_near(double actual, double expected) {
    assert(fabs(actual - expected) < EPSILON);
}

// Initial state: position along +X, velocity along +Y.
// This represents a spacecraft moving in a circular orbit.

void test_prograde_burn(void) {
    Spacecraft ship = {
        {7000000.0, 0.0},
        {0.0, 7500.0}
    };

    Vector2 initial_position = ship.position;
    Vector2 initial_velocity = ship.velocity;

    double delta_v = 10.0;

    apply_impulsive_burn(&ship, BURN_PROGRADE, delta_v);

    assert_near(ship.position.x, initial_position.x);
    assert_near(ship.position.y, initial_position.y);

    assert_near(ship.velocity.x, initial_velocity.x);
    assert_near(ship.velocity.y, initial_velocity.y + delta_v);

    printf("Prograde burn: PASSED\n");
}

void test_retrograde_burn(void) {
    Spacecraft ship = {
        {7000000.0, 0.0},
        {0.0, 7500.0}
    };

    double delta_v = 10.0;

    apply_impulsive_burn(&ship, BURN_RETROGRADE, delta_v);

    assert_near(ship.velocity.x, 0.0);
    assert_near(ship.velocity.y, 7500.0 - delta_v);

    assert_near(ship.position.x, 7000000.0);
    assert_near(ship.position.y, 0.0);

    printf("Retrograde burn: PASSED\n");
}

void test_radial_in_burn(void) {
    Spacecraft ship = {
        {7000000.0, 0.0},
        {0.0, 7500.0}
    };

    double delta_v = 10.0;

    apply_impulsive_burn(&ship, BURN_RADIAL_IN, delta_v);

    assert_near(ship.velocity.x, -delta_v);
    assert_near(ship.velocity.y, 7500.0);

    assert_near(ship.position.x, 7000000.0);
    assert_near(ship.position.y, 0.0);

    printf("Radial-in burn: PASSED\n");
}

void test_radial_out_burn(void) {
    Spacecraft ship = {
        {7000000.0, 0.0},
        {0.0, 7500.0}
    };

    double delta_v = 10.0;

    apply_impulsive_burn(&ship, BURN_RADIAL_OUT, delta_v);

    assert_near(ship.velocity.x, delta_v);
    assert_near(ship.velocity.y, 7500.0);

    assert_near(ship.position.x, 7000000.0);
    assert_near(ship.position.y, 0.0);

    printf("Radial-out burn: PASSED\n");
}

int main(void) {
    test_prograde_burn();
    test_retrograde_burn();
    test_radial_in_burn();
    test_radial_out_burn();

    printf("\nAll maneuver tests passed!\n");

    return 0;
}
