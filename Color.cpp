#include "Color.h"
#include <math.h>
Color::Color()
{
	red = 0;
    green = 0;
	blue = 0;

}

Color::Color(float pRed, float pGreen, float pBlue)
{
	red = pRed;
	green = pGreen;
	blue = pBlue;
}

void Color::clamp()
{
	red = fmin(1,fmax(0, red));
	green = fmin(1, fmax(0, green));
	blue = fmin(1, fmax(0, blue));
}

Color Color:: operator+(const Color &c1)
{
	Color c3;
	c3.red = this->red + c1.red;
	c3.green = this->green + c1.green;
	c3.blue = this->blue + c1.blue;
	c3.clamp();
	return c3;
}

Color Color:: operator-(const Color& c1)
{
	Color c3;
	c3.red = this->red - c1.red;
	c3.green = this->green - c1.green;
	c3.blue = this->blue - c1.blue;
	c3.clamp();
	return c3;
}

Color Color::operator*(float x)
{
	Color c3;
	c3.red = this->red * x;
	c3.green = this->green * x;
	c3.blue = this->blue * x;
	c3.clamp();
	return c3;
}

