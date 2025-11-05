
#ifndef Color_H
#define Color_H
#include <iostream>
using namespace std;
#define Red (Color(1,0,0))
#define Green (Color(0,1,0))
#define   Blue (Color(0,0,1))
#define Black (Color(0,0,0))
#define White (Color(1,1,1))
struct Color
{
	float red;
	float green;
	float blue;
	Color();
	Color(float pRed, float pGreen, float pBlue);
	void clamp();
	Color operator+( const Color&);
	Color operator-(const Color&);
	Color operator*( float x);

};

#endif
#pragma once
