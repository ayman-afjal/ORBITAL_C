
#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "../src/orbit.h"
#include "../src/spacecraft.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0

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

    assert(fabs(
        orbit.periapsis_radius - r
    ) < 1e-3);

    assert(fabs(
        orbit.apoapsis_radius - r
    ) < 1e-3);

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
        {0.0, 7800.0}
    };

    OrbitalElements orbit;

    int success = calculate_orbit(
        ship, EARTH_MU, EARTH_RADIUS, &orbit
    );

    // It is still a mathematically valid ellipse.
    assert(success == 1);

    // But its periapsis is below Earth's surface.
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

    // Current M2.1 implementation only accepts
    // bound elliptical orbits.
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

    printf("--------------------------------\n");
    printf("All orbital mechanics tests passed!\n");

    return 0;
}

