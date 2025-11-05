#include "Vector2.h"
#include <math.h>

Vector2::Vector2()
{
  x=0.0;
  y=0.0;
}

Vector2:: Vector2(float x_val, float y_val)
{
  x= x_val;
  y=y_val;
}

Vector2 Vector2:: operator+(const Vector2& v1)
{
	Vector2 v2;
  v2.x=this->x +v1.x;
  v2.y=this->y + v1.y;
  return v2;
}


Vector2 Vector2::operator-( const Vector2& v1)
{
	Vector2 v2;
  v2.x=this->x-v1.x ;
  v2.y= this->y-v1.y;
  return v2;
}


Vector2 Vector2::operator*( float x)
{
	Vector2 v2;
  v2.x=x*this->x ;
  v2.y= x*this->y ;
  return v2;
}

float Vector2::magnitude()
{
return sqrt(pow(x,2)+pow(y,2));
}

Vector2 Vector2::normalize()
{
  Vector2 vect;
  vect.x= x/magnitude();
  vect.y= y/magnitude();
  return vect;
  
}

Vector2 Vector2::perpendicular()
{
  Vector2 vect;
  vect.x= -y;
  vect.y=x;
  return vect;
}

float Vector2::dot(Vector2 vect)
{
  return (x*vect.x + y*vect.y);
}

float determinant(  Vector2 a, Vector2 b)
{
  return (a.y*b.x - b.y*a.x);
}

Vector4::Vector4()
{
   x = 0.0;
    y = 0.0;
    z = 0.0;
    w = 0.0;
}

Vector4::Vector4(float valX, float valY, float valZ, float valW)
{
    x = valX;
    y = valY;
    z = valZ;
    w = valW;
}

Vector4 Vector4::operator*(float value)
{
  	Vector4 v4;
  v4.x=value*this->x ;
  v4.y= value*this->y ;
  v4.z=value*this->z ;
  v4.w= value*this->w ;
  
  return v4;
}

Vector4 Vector4::operator+(Vector4& vect)
{
    return Vector4(x + vect.x, y + vect.y, z + vect.z, w + vect.w);
   
}

Vector4 Vector4::operator-(Vector4& vect)
{
  return Vector4(x - vect.x, y - vect.y, z - vect.z, w - vect.w);
    
}

float Vector4::magnitude()
{
    return sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));
    
}

Vector4 Vector4::normalize() 
{
    Vector4 vect;
    vect.x =  x/magnitude();
    vect.y =  y/magnitude();
    vect.z =  z/magnitude();
    vect.w=   w/magnitude();
    return vect;
}

float Vector4::dot(Vector4 input)
{
    return (x * input.x) + (y * input.y) + (z * input.z) + (w * input.w);
    
}

Vector4 Vector4::cross(Vector4 vect)
{
  Vector4 perpVect;
  perpVect.x=(this->y *vect.z)- (this->z * vect.y);
  perpVect.y=(this->z *vect.x)- (this->x * vect.z);
  perpVect.z=(this->x *vect.y)- (this->y * vect.x);
  return perpVect;
}

