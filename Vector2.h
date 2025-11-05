#ifndef Vector2_H
#define Vector2_H
#include <iostream>
using namespace std;

struct Vector2
{
float x;
float y;
Vector2();
Vector2(float x, float y);
Vector2 operator*( float x);
Vector2 operator+( const Vector2&);
Vector2 operator-( const Vector2&);
float magnitude();
float dot(Vector2 vector);
Vector2 normalize();
Vector2 perpendicular();
};

float determinant(Vector2 a, Vector2 b);

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
    Vector4();
    Vector4(float pX, float pY, float pZ, float pW);
    Vector4 operator+(Vector4& other);
    Vector4 operator-(Vector4& other);
    Vector4 operator*(float other);
    float magnitude();
    Vector4 normalize();
    float dot(Vector4 other);
    Vector4 cross(Vector4 vect);
};

#endif