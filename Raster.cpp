#include "Raster.h"
#include <fstream>
#include <math.h>
#include "Vector2.h"
#include <limits>
Raster::Raster()
{
  width=0;
  height=0;
  pixels=NULL;
  depthPixels=NULL;
}

Raster::Raster( int pWidth,int pHeight,Color pFillColor)
{
  width= pWidth;
  height=pHeight;
  
  pixels= new Color [width*height];
  depthPixels= new float[width * height];
  for (int i=0; i< (width*height);i++)
    {
  pixels[i]= pFillColor;
  depthPixels[i]= numeric_limits<float>::max();    
    }
}
Raster::~Raster()
{
  delete[] pixels;
  delete[] depthPixels;
}

int Raster::getHeight()
  {
    return height;
  }

 int Raster::getWidth()
  {
    return width;
  }
Color Raster::getColorPixel(int x, int y)
{
  if (x < width && y < height && x >= 0 && y >= 0) 
  {
		int index = (x+(height - 1 - y) * width);
		return pixels[index];
	}
	else
  {
		return Black;
	}
  }
void Raster::setColorPixel(int x, int y, Color pFillColor)
{
	if (x < width && y < height && x >= 0 && y >= 0) 
  {
		int index = (x+(height - 1 - y) * width);

		pixels[index] = pFillColor;

	}

}

void Raster::clear(Color pFillColor) {
	for (int i = 0; i < width * height; i++) {
		pixels[i] = pFillColor;
	}
}

void Raster::writeToPPM()
{
	ofstream file;
   Color temp;
	file.open("FRAME_BUFFER.ppm");
	file << "P3" << endl;
	file << width << " " << height << endl;
	file << "255" << endl;
	
	
	for (int i = height - 1 ; i >= 0 ; i--) 
  {
		for (int j = 0; j < width; j++) 
    {
			temp = getColorPixel(j, i);
			file 
				<< (int) round(temp.red * 255 )<< " " 
				<< (int) round(temp.green * 255) << " "
				<< (int) round(temp.blue * 255 )<< " ";
		}
		file << "\n";
	}
	
	file.close();
}

void Raster::drawLine_DDA(float x1, float y1, float x2, float y2, Color fillColor) 
{
	 if (x2 == x1) 
  { 
        if (y2 < y1) {
            float temp = y1;
            y1 = y2;
            y2 = temp;
            for (int y = y1; y <= y2; y++) {
                setColorPixel(round(x1), y, fillColor);
            }
        }
        else{
            for (int y = y1; y <= y2; y++) {
                setColorPixel(round(x1), y, fillColor);

            }
        }
        return;
}
    
	if (x1>x2)
  {
		float store = x1;
		x1 = x2;
		x2 = store;
		store= y1;
		y1 = y2;
		y2 = store;
  }
	float slope = (y2 - y1) / (x2 - x1);
	if (slope >= -1 && slope <= 1) 
	{
		float y = y1;
		for (int x = x1; x <= x2; x++) 
    {
			if (x < width && y < height && x >= 0 && y >= 0) 
      {
				setColorPixel(x, round(y), fillColor);
				y += slope;
			}
		}
	}
	else if (slope <= -1)
	{
		if (x2 > x1)
    {
			float store = x2;
			x2 = x1;
			x1 = store;
			store = y2;
			y2 = y1;
			y1 = store;
		}
		float x = x2;
		float newSlope = 1/slope;
		for (int y = y2; y >= y1; y--)
      {
			if (x < width && y < height && x >= 0 && y >= 0)
      {
				setColorPixel(round(x), y, fillColor);
				x -= newSlope;
			}
		}
	}

	else 
  {
		float x = x2;
		float newSlope = 1/slope;
		for (int y = y2; y >= y1; y--)
      {
			if (x < width && y < height && x >= 0 && y >= 0)
      {
				setColorPixel(round(x), y, fillColor);
				x -= newSlope;
			}
		}
		}
	}

void Raster::drawLine_DDA_Interpolated(float x1, float y1, float x2, float y2, Color color1, Color color2)
{

    Vector2 vector1(x1, y1);
    Vector2 vector2(x2, y2);
    Vector2 vector3 = vector2 - vector1;
    float vector3_magnitude = vector3.magnitude();
    
    if (x2 == x1) {
        if (y2 < y1) {
            float smaller = y1;
            y1 = y2;
            y2 = smaller;
            for (int y = y1; y <= y2; y++) {
                Vector2 vector4(x1, y);
                Vector2 vector5 =  vector4- vector1;
                float vector2_magnitude = vector5.magnitude();
                float ratio = vector2_magnitude / vector3_magnitude;
                setColorPixel(round(x1), y, ((color2 * ratio)+ (color1 * (1.0 - ratio))));
            }
        }
        else {
            for (int y = y1; y <= y2; y++) {   
               Vector2 vector4(x1, y);
                Vector2 vector5 = vector4 - vector1;
                float vector2_magnitude = vector5.magnitude();
                float ratio = vector2_magnitude / vector3_magnitude;
                setColorPixel(round(x1), y, ((color2 * ratio)+ (color1 * (1.0 - ratio))));
            }
        }
        return;
    }
 
    if (x2 < x1) {
        float temp = x1;
        x1 = x2;
        x2 = temp;
        temp = y1;
        y1 = y2;
        y2 = temp;
    }

    float slope = (y2 - y1) / (x2 - x1);

    if (slope >= -1 && slope <= 1)
    {
        float y = y1;
        for (int x = x1; x <= x2; x++) {
            if (x < width && y < height && x >= 0 && y >= 0) {
                Vector2 vector4(x, y);
                Vector2 vector5 = vector4 - vector1;
                float vector2_magnitude = vector5.magnitude();
                float ratio = vector2_magnitude / vector3_magnitude;
                setColorPixel(x, round(y), ((color2 * ratio)+ (color1 * (1.0 - ratio))));
                y= y+slope;
            }
        }
    }
    else if (slope <= -1)
    {
        if (x2 > x1) 
        {
            float temp = x2;
            x2 = x1;
            x1 = temp;
            temp = y2;
            y2 = y1;
            y1 = temp;
        }
        float x = x2;
        float slope = (x2 - x1) / (y2 - y1);
        for (int y = y2; y >= y1; y--) {
            if (x < width && y < height && x >= 0 && y >= 0) {
                Vector2 vector4(x, y);
                Vector2 vector5 = vector4 - vector1;
                float vector2_magnitude = vector5.magnitude();
                float ratio = vector2_magnitude / vector3_magnitude;
                setColorPixel(round(x), y, ((color2 * ratio)+ (color1 * (1.0 - ratio))));
                x = x- slope;
            }
        }
    }

    else
    {
        float x = x2;
        float slope = (x2-x1) / (y2-y1);
        for (int y = y2; y >= y1; y--) {
            if (x < width && y < height && x >= 0 && y >= 0) {
                Vector2 vector4(x, y);
                Vector2 vector5 = vector4 - vector1;
                float vector2_magnitude = vector5.magnitude();
                float ratio = vector2_magnitude / vector3_magnitude;
                setColorPixel(round(x), y, ((color2 * ratio)+ (color1 * (1.0 - ratio))));
                x= x-slope;
            }
        }
    }
}

void Raster::drawTriangle_DotProduct(Triangle2D t1) {
   
   
    float sortX[] = { t1.v1.x, t1.v2.x, t1.v3.x };
    float sortY[] = { t1.v1.y, t1.v2.y, t1.v3.y };
    float xMax = sortX[0];
    float xMin = sortX[0];
    float yMax = sortY[0];
    float yMin = sortY[0];
  
    if (t1.v1.x == t1.v2.x || t1.v2.x == t1.v3.x || t1.v1.x == t1.v3.x)
    {
        cout << "These can't be points for triangle" << endl;
    }
    for (int i = 0; i < 3; i++)
    {
        if (sortX[i] > xMax)
        {
            xMax = sortX[i];
        }
        else if (sortX[i] < xMin)
        {
            xMin = sortX[i];
        }
    }

    for (int i = 0; i < 3; i++)
    {
        if (sortY[i] > yMax)
        {
            yMax = sortY[i];
        }
        else if (sortY[i] < yMin)
        {
            yMin = sortY[i];
        }
    }

    for (int x = xMin; x <= xMax; x++) {
        for (int y = yMin; y <= yMax; y++) {
              bool value= false ;
              Vector2 edge1 = t1.v2 - t1.v1;
              Vector2 perp1 = edge1.perpendicular();
              Vector2 g1 = Vector2(x, y) - t1.v1;
              float dot1 = perp1.dot(g1);
              Vector2 edge2 = t1.v3 - t1.v2;
              Vector2 perp2 = edge2.perpendicular();
              Vector2 g2 = Vector2(x, y) - t1.v2;
              float dot2 = perp2.dot(g2);
             Vector2 edge3 = t1.v1 - t1.v3;
             Vector2 perp3= edge3.perpendicular();
             Vector2 g3 = Vector2(x, y) - t1.v3;
             float dot3= perp3.dot(g3);
            if (dot1 >= 0 && dot2 >= 0 && dot3 >= 0) 
                {
                 value= true;
                }
                 else 
                {
                value= false;
                }
            if (value==true)
            {
                setColorPixel(x, y, t1.c1); 
            }
        }
    }
} 



void Raster::drawTriangle3D_Barycentric(Triangle3D T) {
  if(T.shouldDraw==false){
    return;
    }
    else {
  
  Triangle2D myTri(T);
  float xCoordinate[] = {T.v1.x, T.v2.x, T.v3.x};
  float yCoordinate[] = {T.v1.y, T.v2.y, T.v3.y};

  float maxX = xCoordinate[0];
  float minX = xCoordinate[0];
  float maxY = yCoordinate[0];
  float minY = yCoordinate[0];

  for (int i = 0; i < 3; i++) 
  {
    if (xCoordinate[i] > maxX) 
    {
      maxX = xCoordinate[i];
    } 
    else if (xCoordinate[i] <minX) {
    minX = xCoordinate[i];
    }
  }

  for (int i = 0; i < 3; i++) {
    if (yCoordinate[i] > maxY) {
      maxY = yCoordinate[i];
    } else if (yCoordinate[i] < minY) {
      minY = yCoordinate[i];
    }
  }

  for (int x = minX; x <=maxX; x++) {
    for (int y = minY; y <= maxY; y++) {
      
      float lambda1 = 0.0;
      float lambda2 = 0.0;
      float lambda3 = 0.0;
      
      myTri.calculateBarycentricCoordinates(Vector2(float(x), float(y)), lambda1, lambda2, lambda3);
      
      if (lambda1 >= 0.0 && lambda1 <= 1.0 && lambda2 >= 0.0 &   lambda2 <= 1.0 && lambda3 >= 0.0 && lambda3 <= 1.0)
      {    if((T.v1.z*lambda1 + T.v2.z*lambda2 + T.v3.z*lambda3) < getDepthPixel(x, y)){ 
          setColorPixel(x, y, T.c1*lambda1 + T.c2*lambda2 + T.c3*lambda3);
          setDepthPixel(x, y, T.v1.z*lambda1 + T.v2.z*lambda2 + T.v3.z*lambda3);
        }
        }
        
      }
    }
  }
  }

void Raster::drawModel(Model _model)
{
    for(int i = 0; i<_model.numTriangles(); i++)
    {
        drawTriangle3D_Barycentric(_model[i]);
    }
}

float Raster::getDepthPixel(int x, int y) {
    if (x < width && y < height && x >= 0 && y >= 0) {
        int result = ((height - 1 - y) * width + x);
        return depthPixels[result];
    }
    else {
        return numeric_limits<float>::max();
    }
}

void Raster::setDepthPixel(int x, int y, float depth)
{
    if (x < width && y < height && x >= 0 && y >= 0) {
        int result = ((height - 1 - y) * width + x);
        depthPixels[result] = depth;

    }
}


void Raster::clear(float depth) {
    for (int i = 0; i < width * height; i++) {
        depthPixels[i] = depth;
    }
}

