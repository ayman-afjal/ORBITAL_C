#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "../src/spacecraft.h"
#include "../src/manuoevre.h"
#include "../src/vector2.h"
#include "../src/hoffman.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0
#define EPSILON 1e-3  // 1 mm / 1 mm/s tolerance for orbital scales

void assert_near(double actual, double expected) {
    if (fabs(actual - expected) >= EPSILON) {
        printf("ASSERTION FAILED: actual = %.6f, expected = %.6f\n", actual, expected);
    }
    assert(fabs(actual - expected) < EPSILON);
}

// Test 1: Ascending transfer (400 km LEO to 35,786 km GEO)
void test_hohmann_ascending(void) {
    double r1 = EARTH_RADIUS + 400000.0;      // 6,771,000 m
    double r2 = EARTH_RADIUS + 35786000.0;    // 42,157,000 m
    double v1 = sqrt(EARTH_MU / r1);

    Spacecraft ship = {
        {r1, 0.0},
        {0.0, v1}
    };

    h_burns burns;
    compute_hohmann_burns(&ship, EARTH_MU, r2, &burns);

    // Analytical expected values
    assert_near(burns.a, 24464000.0);
    assert_near(burns.del_v1, 2399.352156);
    assert_near(burns.del_v2, 1457.226286);
    assert_near(burns.TOF, 19040.229856);

    printf("Hohmann ascending (LEO -> GEO): PASSED\n");
}

// Test 2: Descending transfer (GEO down to LEO)
// Expect negative delta-v values (retrograde burns) and identical TOF
void test_hohmann_descending(void) {
    double r1 = EARTH_RADIUS + 35786000.0;    // Starting at GEO
    double r2 = EARTH_RADIUS + 400000.0;      // Dropping to LEO
    double v1 = sqrt(EARTH_MU / r1);

    Spacecraft ship = {
        {r1, 0.0},
        {0.0, v1}
    };

    h_burns burns;
    compute_hohmann_burns(&ship, EARTH_MU, r2, &burns);

    assert_near(burns.a, 24464000.0);
    assert_near(burns.del_v1, -1457.226286);
    assert_near(burns.del_v2, -2399.352156);
    assert_near(burns.TOF, 19040.229856);

    printf("Hohmann descending (GEO -> LEO): PASSED\n");
}

// Test 3: Same-orbit edge case (r_target == r_initial)
// Expect zero delta-v and TOF equal to half the circular orbital period
// Test 3: Same-orbit edge case (r_target == r_initial)
// Expect zero delta-v and TOF equal to half the circular orbital period
void test_hohmann_zero_transfer(void) {
    double r1 = EARTH_RADIUS + 400000.0;
    double v1 = sqrt(EARTH_MU / r1);

    Spacecraft ship = {
        {r1, 0.0},
        {0.0, v1}
    };

    h_burns burns;
    compute_hohmann_burns(&ship, EARTH_MU, r1, &burns);

    double expected_half_period = M_PI * sqrt((r1 * r1 * r1) / EARTH_MU);

    assert_near(burns.a, r1);
    assert_near(burns.del_v1, 0.0);
    assert_near(burns.del_v2, 0.0);
    assert_near(burns.TOF, expected_half_period);

    printf("Hohmann zero-transfer edge case: PASSED\n");
}


// Test 4: Integration with apply_impulsive_burn from manuoevre.h
void test_hohmann_burn_execution(void) {
    double r1 = EARTH_RADIUS + 400000.0;
    double r2 = EARTH_RADIUS + 35786000.0;
    double v1 = sqrt(EARTH_MU / r1);

    Spacecraft ship = {
        {r1, 0.0},
        {0.0, v1}
    };

    h_burns burns;
    compute_hohmann_burns(&ship, EARTH_MU, r2, &burns);

    // Apply Burn 1 using your maneuver module
    if (burns.del_v1 >= 0.0) {
        apply_impulsive_burn(&ship, BURN_PROGRADE, burns.del_v1);
    } else {
        apply_impulsive_burn(&ship, BURN_RETROGRADE, fabs(burns.del_v1));
    }

    // Verify new speed matches required transfer perigee speed
    double expected_vp = sqrt(EARTH_MU * (2.0 / r1 - 1.0 / burns.a));
    assert_near(ship.velocity.x, 0.0);
    assert_near(ship.velocity.y, expected_vp);

    printf("Hohmann + apply_impulsive_burn integration: PASSED\n");
}

int main(void) {
    test_hohmann_ascending();
    test_hohmann_descending();
    test_hohmann_zero_transfer();
    test_hohmann_burn_execution();

    printf("\nAll Hohmann transfer tests passed!\n");
    return 0;
}
