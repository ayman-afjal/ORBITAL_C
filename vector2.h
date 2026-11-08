#ifndef VECTOR_H
#define VECTOR_H

typedef struct
{
	double x;
	double y;
} Vector2;

Vector2 add(Vector2 a, Vector2 b);
Vector2 subtract(Vector2 a, Vector2 b);
Vector2 scalar_multiply(Vector2 a, double b);
Vector2 normalize(Vector2 a);
double distance(Vector2 a, Vector2 b);
double magnitute(Vector2 a, Vector2 b);
double dot(Vector2 a, Vector2 b);

#endif

