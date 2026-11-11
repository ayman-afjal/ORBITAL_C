
#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "../src/physics.h"
#include "../src/vector2.h"

#define EARTH_MU 3.986004418e14
#define EPSILON 1e-6

void test_gravity_x_axis(void) {
    Vector2 position = {7000000.0, 0.0};
    Vector2 acceleration;

    int success = gravitational_acceleration(
        position, EARTH_MU, &acceleration
    );

    assert(success == 1);
    assert(acceleration.x < 0.0);
    assert(fabs(acceleration.y) < EPSILON);

    double expected = -EARTH_MU / (7000000.0 * 7000000.0);

    assert(fabs(acceleration.x - expected) < EPSILON);

}

void test_gravity_y_axis(void) {
    Vector2 position = {0.0, 7000000.0};
    Vector2 acceleration;

    int success = gravitational_acceleration(
        position, EARTH_MU, &acceleration
    );

    assert(success == 1);
    assert(fabs(acceleration.x) < EPSILON);
    assert(acceleration.y < 0.0);
}

void test_inverse_square_law(void) {
    Vector2 p1 = {7000000.0, 0.0};
    Vector2 p2 = {14000000.0, 0.0};

    Vector2 a1, a2;

    gravitational_acceleration(p1, EARTH_MU, &a1);
    gravitational_acceleration(p2, EARTH_MU, &a2);

    double mag1 = magnitude(a1);
    double mag2 = magnitude(a2);

    // Doubling distance should reduce gravity to one quarter.
    assert(fabs(mag1 / mag2 - 4.0) < 1e-9);
}

void test_zero_position(void) {
    Vector2 position = {0.0, 0.0};
    Vector2 acceleration;

    int success = gravitational_acceleration(
        position, EARTH_MU, &acceleration
    );

    assert(success == 0);
}

int main(void) {
    printf("\nPHYSICS TESTS\n");
    printf("-------------------------\n");

    test_gravity_x_axis();
    test_gravity_y_axis();
    test_inverse_square_law();
    test_zero_position();

    printf("All physics tests passed!\n");

    return 0;
}

