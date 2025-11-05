

#include "Matrix.h"
#include <math.h>

using namespace std;

Matrix4::Matrix4()
{
    ix = 1;
    jx = 0;
    kx = 0;
    ox = 0;
    iy = 0;
    jy = 1;
    ky = 0;
    oy = 0;
    iz = 0;
    jz = 0;
    kz = 1;
    oz = 0;
    iw = 0;
    jw = 0;
    kw = 0;
    ow = 1;
}

Matrix4::Matrix4(float _ix, float _jx, float _kx, float _ox,
        float _iy, float _jy, float _ky, float _oy,
        float _iz, float _jz, float _kz, float _oz,
        float _iw, float _jw, float _kw, float _ow)
{
    ix = _ix;
    jx = _jx;
    kx = _kx;
    ox = _ox;
    iy = _iy;
    jy = _jy;
    ky = _ky;
    oy = _oy;
    iz = _iz;
    jz = _jz;
    kz = _kz;
    oz = _oz;
    iw = _iw;
    jw = _jw;
    kw = _kw;
    ow = _ow;
}

Vector4 Matrix4::operator*(Vector4 v)
{
  
	Vector4 vect;
    vect.x = (v.x * ix) + (v.y * jx) + (v.z * kx) + (v.w * ox);
    vect.y = (v.x * iy) + (v.y * jy) + (v.z * ky) + (v.w * oy);
    vect.z = (v.x * iz) + (v.y * jz) + (v.z * kz) + (v.w * oz);
    vect.w = (v.x * iw) + (v.y * jw) + (v.z * kw) + (v.w * ow);
    return vect;


}

Matrix4 Matrix4::operator*(Matrix4 matrix)
{
	Vector4 i = Vector4(matrix.ix, matrix.iy, matrix.iz, matrix.iw);
    Vector4 j = Vector4(matrix.jx, matrix.jy, matrix.jz, matrix.jw);
    Vector4 k = Vector4(matrix.kx, matrix.ky, matrix.kz, matrix.kw);
    Vector4 o = Vector4(matrix.ox, matrix.oy, matrix.oz, matrix.ow);
    i =  *this * i;
    j = *this * j;
    k=  *this * k;
    o = *this * o;
    Matrix4 result;
    result.ix = i.x;
    result.iy = i.y;
    result.iz = i.z;
    result.iw = i.w;
    result.jx = j.x;
    result.jy = j.y;
    result.jz = j.z;
    result.jw = j.w;
    result.kx = k.x;
    result.ky = k.y;
    result.kz = k.z;
    result.kw = k.w;
    result.ox = o.x;
    result.oy = o.y;
    result.oz = o.z;
    result.ow = o.w;
		return result;
}

Matrix4 Translate3D(float tX, float tY, float tZ)
{
return Matrix4(1, 0, 0, tX,
                              0, 1, 0, tY,
                              0, 0, 1, tZ,
                              0, 0, 0, 1);
}

Matrix4 Scale3D(float sX, float sY, float sZ)
{
return
  Matrix4(sX, 0, 0, 0,
        0, sY, 0, 0,
        0, 0, sZ, 0,
        0, 0, 0, 1);

}

Matrix4 RotateX3D(float degrees)
{
float radians = degrees * M_PI / 180.0;
return 
Matrix4(1, 0, 0, 0,
0, cosf(radians), sinf(radians), 0,
0, -sinf(radians), cosf(radians), 0,
0, 0, 0, 1);

}

Matrix4 RotateY3D(float degrees)
{
float radians = degrees * M_PI / 180.0;
return
Matrix4(cosf(radians), 0, -sinf(radians), 0,
0, 1, 0, 0,
sinf(radians), 0, cosf(radians), 0,
0, 0, 0, 1);

}


Matrix4 RotateZ3D(float degrees)
{

float radians = degrees * (M_PI / 180.0);
return
Matrix4(cosf(radians), sinf(radians), 0, 0,
       -sinf(radians), cosf(radians), 0, 0,
         0, 0,1, 0,
         0, 0, 0, 1);

}

Matrix4 Rotate3D(float degreesX, float degreesY, float degreesZ)
{

  return RotateX3D(degreesX) * RotateY3D(degreesY) * RotateZ3D(degreesZ);

}

Matrix4 Rotate3D(float degrees, Vector4 vec)
{
		float alpha = atanf(vec.x/vec.z);
    float beta = acosf(vec.y/vec.magnitude());
		alpha = alpha * (180.0/ M_PI);
		beta = beta * (180.0/ M_PI);
  
  Matrix4 rotate3D= RotateY3D(-alpha) * RotateX3D(-beta) * RotateY3D(degrees) * RotateX3D(beta) * RotateY3D(alpha);
  
    return rotate3D;
}


void Matrix4::print()
{
    cout << ix << " " << jx << " " << kx << " " << ox << endl;
    cout << iy << " " << jy << " " << ky << " " << oy << endl;
    cout << iz << " " << jz << " " << kz << " " << oz << endl;
    cout << iw << " " << jw << " " << kw << " " << ow << endl;

}

Matrix4 LookAt(Vector4 eye, Vector4 spot, Vector4 up)
{
  Matrix4 translate;
  Matrix4 result;
  Vector4 look= (spot-eye).normalize();
  Vector4 right=look.cross(up).normalize();
  up=up.normalize();
  translate.ox=-eye.x;
  translate.oy=-eye.y;
  translate.oz=-eye.z;
  result.ix = right.x;
    result.iy = up.x;
    result.iz = -look.x;
    result.iw = 0;
    result.jx = right.y;
    result.jy = up.y;
    result.jz = -look.y;
    result.jw = 0;
    result.kx = right.z;
    result.ky = up.z;
    result.kz = -look.z;
    result.kw = 0;
    result.ox = 0;
    result.oy = 0;
    result.oz = 0;
    result.ow = 1;
		return result*translate;
} 


Matrix4 Orthographic(float minX, float maxX, float minY, float maxY, float minZ, float maxZ)
{
	Matrix4 translate = Translate3D(-(minX + maxX)/2, -(minY + maxY)/2, -(minZ + maxZ)/2);
	Matrix4 scale = Scale3D(2/(maxX - minX), 2/(maxY - minY), 2/(maxZ - minZ));
	return scale*translate;
}

Matrix4 Perspective(float fovY, float aspect, float nearZ, float farZ)
{ float angle= fovY* M_PI / 180.0;
	float F = 1/(tan(angle/2));
	Matrix4 perspectiveMatrix = Matrix4(F/aspect, 0, 0, 0,
																0, F, 0, 0,
																0, 0, (farZ + nearZ)/(nearZ - farZ), (2*nearZ*farZ)/(nearZ - farZ),
																0, 0, -1, 0);
	return perspectiveMatrix;

}

Matrix4 Viewport(float x, float y, float width, float height)
{
	Matrix4 step1 = Translate3D(1, 1, -1);
  Matrix4 step2 = Scale3D(0.5, 0.5, 0.5);
  Matrix4 step3 = Scale3D(width, height, 1);
  Matrix4 step4 = Translate3D(x, y, 0);
  
	return step4*step3*step2*step1;
}

