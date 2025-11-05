
#ifndef Raster_H
#define Raster_H
#include <iostream>
#include "Color.h"
#include "Triangle2D.h"
#include "Model.h"
using namespace std;
class Raster
{
private:
int width;
int height;
Color* pixels;
float* depthPixels;

public:
Raster();
~Raster();
Raster(int pWidth,int pHeight,Color pFillColor);
int getWidth();
int getHeight();
Color getColorPixel(int x, int y);
void setColorPixel(int x, int y, Color pFillColor);
void clear(Color pFillColor);
void writeToPPM();

void drawLine_DDA(float x1, float y1, float x2, float y2, Color fillColor);

void drawLine_DDA_Interpolated(float x1, float y1, float x2, float y2, Color color1, Color color2);
void drawTriangle_DotProduct(Triangle2D t1);
void drawTriangle3D_Barycentric(Triangle3D T);

void drawModel(Model _model);
float getDepthPixel(int x, int y);
void setDepthPixel(int x, int y, float depth);
void clear(float depth);
};



#endif