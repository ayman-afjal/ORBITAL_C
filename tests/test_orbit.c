
#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "../src/orbit.h"
#include "../src/spacecraft.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0
#define PI 3.14159265358979323846

#define EPSILON 1e-6

void test_circular_orbit(void) {
    double r = EARTH_RADIUS + 400000.0;
    double circular_velocity = sqrt(EARTH_MU / r);

    Spacecraft ship = {
        {r, 0.0},
        {0.0, circular_velocity}
    };

    OrbitalElements orbit;

    int success = calculate_orbit(
        ship, EARTH_MU, EARTH_RADIUS, &orbit
    );

    assert(success == 1);
    assert(orbit.eccentricity < 1e-6);

    assert(fabs(orbit.periapsis_radius - r) < 1e-3);
    assert(fabs(orbit.apoapsis_radius - r) < 1e-3);

    assert(orbit.orbital_period > 0.0);
}

void test_elliptical_orbit(void) {
    double r = EARTH_RADIUS + 400000.0;

    Spacecraft ship = {
        {r, 0.0},
        {0.0, 7600.0}
    };

    OrbitalElements orbit;

    int success = calculate_orbit(
        ship, EARTH_MU, EARTH_RADIUS, &orbit
    );

    assert(success == 1);
    assert(orbit.eccentricity > 0.0);
    assert(orbit.eccentricity < 1.0);
    assert(orbit.apoapsis_radius > orbit.periapsis_radius);
    assert(orbit.orbital_period > 0.0);
}

void test_earth_intersecting_orbit(void) {
    double r = EARTH_RADIUS + 400000.0;

    Spacecraft ship = {
        {r, 0.0},
        {0.0, 7400.0}
    };

    OrbitalElements orbit;

    int success = calculate_orbit(
        ship, EARTH_MU, EARTH_RADIUS, &orbit
    );

    assert(success == 1);
    assert(orbit.periapsis_altitude < 0.0);
}

void test_hyperbolic_trajectory(void) {
    double r = EARTH_RADIUS + 400000.0;

    Spacecraft ship = {
        {r, 0.0},
        {0.0, 12000.0}
    };

    OrbitalElements orbit;

    int success = calculate_orbit(
        ship, EARTH_MU, EARTH_RADIUS, &orbit
    );

    assert(success == 0);
}

void test_invalid_gravitational_parameter(void) {
    Spacecraft ship = {
        {7000000.0, 0.0},
        {0.0, 7500.0}
    };

    OrbitalElements orbit;

    int success = calculate_orbit(
        ship, 0.0, EARTH_RADIUS, &orbit
    );

    assert(success == 0);
}

/* PHASE ANGLE TESTS */

void test_phase_angle_standard_hohmann(void) {
    double r1 = EARTH_RADIUS + 400000.0;
    double r2 = EARTH_RADIUS + 35786000.0;

    double a_transfer = (r1 + r2) / 2.0;

    double transfer_time =
        PI * sqrt(pow(a_transfer, 3) / EARTH_MU);

    double phase_angle = calculate_phase_angle(
        EARTH_MU,
        r2,
        transfer_time
    );

    double target_angular_velocity =
        sqrt(EARTH_MU / pow(r2, 3));

    double expected =
        PI - target_angular_velocity * transfer_time;

    assert(fabs(phase_angle - expected) < EPSILON);
    assert(phase_angle > 0.0 && phase_angle < PI);
}

void test_phase_angle_zero_inputs(void) {
    double r_target = EARTH_RADIUS + 35786000.0;

    // Zero transfer time means zero target angular displacement.
    assert(fabs(
        calculate_phase_angle(EARTH_MU, r_target, 0.0) - PI
    ) < EPSILON);

    // Invalid gravitational parameter should return NAN.
    assert(isnan(
        calculate_phase_angle(0.0, r_target, 5000.0)
    ));
}

void test_phase_angle_negative_result(void) {
    /*
     * Choose a target radius and transfer time such that
     * target angular displacement exceeds PI radians.
     */
    double r_target = 7000000.0;
    double angular_velocity =
        sqrt(EARTH_MU / pow(r_target, 3));

    double transfer_time = 4000.0;

    // Confirm this test actually produces a negative angle.
    assert(angular_velocity * transfer_time > PI);

    double phase_angle = calculate_phase_angle(
        EARTH_MU,
        r_target,
        transfer_time
    );

    double expected = PI - angular_velocity * transfer_time;

    assert(phase_angle < 0.0);
    assert(fabs(phase_angle - expected) < EPSILON);
}

int main(void) {
    printf("\nORBITAL MECHANICS TESTS\n");
    printf("--------------------------------\n");

    test_circular_orbit();
    printf("[PASS] Circular orbit\n");

    test_elliptical_orbit();
    printf("[PASS] Elliptical orbit\n");

    test_earth_intersecting_orbit();
    printf("[PASS] Earth-intersecting ellipse\n");

    test_hyperbolic_trajectory();
    printf("[PASS] Hyperbolic trajectory rejection\n");

    test_invalid_gravitational_parameter();
    printf("[PASS] Invalid gravitational parameter\n");

    test_phase_angle_standard_hohmann();
    printf("[PASS] Phase angle (LEO to GEO Hohmann)\n");

    test_phase_angle_zero_inputs();
    printf("[PASS] Phase angle (Zero inputs)\n");

    test_phase_angle_negative_result();
    printf("[PASS] Phase angle (Negative angle)\n");

    printf("--------------------------------\n");
    printf("All orbital mechanics tests passed!\n");

    return 0;
}
