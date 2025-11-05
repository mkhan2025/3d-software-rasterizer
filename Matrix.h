#ifndef Matrix_h
#define Matrix_h
#include "Vector2.h"

struct Matrix4
{
    float ix;
    float jx;
    float kx;
    float ox;
    float iy;
    float jy;
    float ky;
    float oy;
    float iz;
    float jz;
    float kz;
    float oz;
    float iw;
    float jw;
    float kw;
    float ow;

    Matrix4();

    Matrix4(float _ix, float _jx, float _kx, float _ox,
        float _iy, float _jy, float _ky, float _oy,
        float _iz, float _jz, float _kz, float _oz,
        float _iw, float _jw, float _kw, float _ow);

    Vector4 operator*(Vector4 other);

    Matrix4 operator*(Matrix4 other);
    void print();
};

Matrix4 Translate3D(float tX, float tY, float tZ);
Matrix4 Scale3D(float sX, float sY, float sZ);
Matrix4 RotateX3D(float degrees);
Matrix4 RotateY3D(float degrees);
Matrix4 RotateZ3D(float degrees);
Matrix4 Rotate3D(float degreesX, float degreesY, float degreesZ);
Matrix4 Rotate3D(float degrees, Vector4 vec);
Matrix4 LookAt(Vector4 eye, Vector4 spot, Vector4 up);
Matrix4 Orthographic(float minX, float maxX, float minY, float maxY, float minZ, float maxZ);
Matrix4 Perspective(float fovY, float aspect, float nearZ, float farZ);
Matrix4 Viewport(float x, float y, float width, float height);

#endif