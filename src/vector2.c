#include "vector2.h"
#include <math.h>

Vector2 add(Vector2 a, Vector2 b) {
    Vector2 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
}

Vector2 subtract(Vector2 a, Vector2 b) {
    Vector2 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
}

Vector2 scalar_multiply(Vector2 a, double b) {
    Vector2 result;
    result.x = a.x * b;
    result.y = a.y * b;
    return result;
}

Vector2 normalize(Vector2 a) {
    Vector2 result = {0.0, 0.0};
    double mag = sqrt((a.x * a.x) + (a.y * a.y));

    // Prevent division by zero if it's a zero vector
    if (mag == 0.0) {
        return result;
    }

    result.x = a.x / mag;
    result.y = a.y / mag;

    return result;
}

double distance(Vector2 a, Vector2 b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt((dx * dx) + (dy * dy));
}

double dot(Vector2 a, Vector2 b) {
    return (a.x * b.x) + (a.y * b.y); 
}

double cross(Vector2 a, Vector2 b) {
	return (a.x * b.y) - (a.y * b.x);
}

double magnitude(Vector2 a) {
    return sqrt((a.x * a.x) + (a.y * a.y));
}
