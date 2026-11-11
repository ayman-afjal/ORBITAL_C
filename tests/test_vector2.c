
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/vector2.h"

#define EPSILON 1e-9

void test_addition(void) {
    Vector2 a = {3.0, 4.0};
    Vector2 b = {1.0, 2.0};

    Vector2 result = add(a, b);

    assert(fabs(result.x - 4.0) < EPSILON);
    assert(fabs(result.y - 6.0) < EPSILON);
}

void test_subtraction(void) {
    Vector2 a = {5.0, 8.0};
    Vector2 b = {2.0, 3.0};

    Vector2 result = subtract(a, b);

    assert(fabs(result.x - 3.0) < EPSILON);
    assert(fabs(result.y - 5.0) < EPSILON);
}

void test_scalar_multiplication(void) {
    Vector2 a = {3.0, 4.0};

    Vector2 result = scalar_multiply(a, 2.0);

    assert(fabs(result.x - 6.0) < EPSILON);
    assert(fabs(result.y - 8.0) < EPSILON);
}

void test_dot_product(void) {
    Vector2 a = {3.0, 4.0};
    Vector2 b = {2.0, 5.0};

    double result = dot(a, b);

    assert(fabs(result - 26.0) < EPSILON);
}

void test_magnitude(void) {
    Vector2 a = {3.0, 4.0};

    double result = magnitude(a);

    assert(fabs(result - 5.0) < EPSILON);
}

int main(void) {
    printf("\nVECTOR2 TESTS\n");
    printf("-------------------------\n");

    test_addition();
    test_subtraction();
    test_scalar_multiplication();
    test_dot_product();
    test_magnitude();

    printf("All vector tests passed!\n");

    return 0;
}

