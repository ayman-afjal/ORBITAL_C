
#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "../src/integrator.h"
#include "../src/spacecraft.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0

#define POSITION_TOL 1e-4
#define VELOCITY_TOL 1e-7

// Test 1: Verify one RK4 timestep against the analytical
// solution of a circular orbit.
void test_circular_orbit_step(void) {
    double radius = EARTH_RADIUS + 400000.0;
    double speed = sqrt(EARTH_MU / radius);

    Spacecraft ship = {
        {radius, 0.0},
        {0.0, speed}
    };

    double dt = 1.0;
    double angular_velocity = speed / radius;
    double angle = angular_velocity * dt;

    double expected_x = radius * cos(angle);
    double expected_y = radius * sin(angle);

    double expected_vx = -speed * sin(angle);
    double expected_vy = speed * cos(angle);

    integrate(&ship, EARTH_MU, dt);

    assert(fabs(ship.position.x - expected_x) < POSITION_TOL);
    assert(fabs(ship.position.y - expected_y) < POSITION_TOL);

    assert(fabs(ship.velocity.x - expected_vx) < VELOCITY_TOL);
    assert(fabs(ship.velocity.y - expected_vy) < VELOCITY_TOL);
}

// Test 2: A circular orbit should return approximately
// to its initial state after one orbital period.
void test_full_circular_orbit(void) {
    double radius = EARTH_RADIUS + 400000.0;
    double speed = sqrt(EARTH_MU / radius);

    double period = 2.0 * M_PI * sqrt(
        radius * radius * radius / EARTH_MU
    );

    Spacecraft ship = {
        {radius, 0.0},
        {0.0, speed}
    };

    double elapsed = 0.0;

    while (elapsed < period) {
        double dt = fmin(1.0, period - elapsed);

        integrate(&ship, EARTH_MU, dt);
        elapsed += dt;
    }

    assert(fabs(ship.position.x - radius) < 1.0);
    assert(fabs(ship.position.y) < 1.0);

    assert(fabs(ship.velocity.x) < 0.01);
    assert(fabs(ship.velocity.y - speed) < 0.01);
}

// Test 3: A zero timestep must not change the state.
void test_zero_timestep(void) {
    Spacecraft ship = {
        {7000000.0, 0.0},
        {0.0, 7500.0}
    };

    Spacecraft original = ship;

    integrate(&ship, EARTH_MU, 0.0);

    assert(ship.position.x == original.position.x);
    assert(ship.position.y == original.position.y);

    assert(ship.velocity.x == original.velocity.x);
    assert(ship.velocity.y == original.velocity.y);
}

// Test 4: Smaller timesteps should produce a more accurate
// result for the same circular-orbit propagation duration.
double calculate_position_error(double dt) {
    double radius = EARTH_RADIUS + 400000.0;
    double speed = sqrt(EARTH_MU / radius);

    Spacecraft ship = {
        {radius, 0.0},
        {0.0, speed}
    };

    double duration = 600.0;
    double elapsed = 0.0;

    while (elapsed < duration) {
        double step = fmin(dt, duration - elapsed);

        integrate(&ship, EARTH_MU, step);
        elapsed += step;
    }

    double angle = speed / radius * duration;

    double exact_x = radius * cos(angle);
    double exact_y = radius * sin(angle);

    double error_x = ship.position.x - exact_x;
    double error_y = ship.position.y - exact_y;

    return sqrt(error_x * error_x + error_y * error_y);
}

void test_timestep_convergence(void) {
    double coarse_error = calculate_position_error(10.0);
    double fine_error = calculate_position_error(5.0);

    assert(fine_error < coarse_error);
}

int main(void) {
    printf("\nINTEGRATOR TESTS\n");
    printf("-------------------------\n");

    test_circular_orbit_step();
    printf("[PASS] Circular orbit timestep\n");

    test_full_circular_orbit();
    printf("[PASS] Full orbital revolution\n");

    test_zero_timestep();
    printf("[PASS] Zero timestep\n");

    test_timestep_convergence();
    printf("[PASS] Timestep convergence\n");

    printf("\nAll RK4 integrator tests passed!\n");

    return 0;
}
