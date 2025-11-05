#include <iostream>
#include "Color.h"
#include "Raster.h"
#include "Triangle2D.h"
#include "Vector2.h"
#include "Matrix.h"
#define WIDTH 100
#define HEIGHT 100
int main() {
  Raster myRaster(WIDTH, HEIGHT, White);
  Model teapot, bunny;
  teapot.readFromOBJFile("./teapot.obj",Red);
 // bunny.readFromOBJFile("./bunny.obj",Blue);
  
  Matrix4 modelMatrixTeapot=Translate3D(50,50,-30)* RotateZ3D(45.0)* Scale3D(0.5,0.5,0.5);
  Vector4 eye(50,50,30,1);
  Vector4 spot(50,50,-30,1);
  teapot.performBackfaceCulling(eye,spot);
  // Matrix4 modelMatrixBunny=Translate3D(70,30,-60)* RotateZ3D(-20.0)* Scale3D(500,500,500);
  
  Matrix4 viewMatrix=LookAt(eye, spot, Vector4(0,1,0,0));
  
  Matrix4 perspectiveMatrix= Perspective(70.0,myRaster.getWidth()/myRaster.getHeight(), 0.01,88.5);

  Matrix4 viewportMatrix= Viewport(0,0,myRaster.getWidth(),myRaster.getHeight());
  
  teapot.transform(perspectiveMatrix* viewMatrix* modelMatrixTeapot);
  //bunny.transform(perspectiveMatrix* viewMatrix* modelMatrixBunny);
  
  teapot.homogenize();
 // bunny.homogenize();
  
  teapot.transform(viewportMatrix);
  //bunny.transform(viewportMatrix);
  
  myRaster.drawModel(teapot);
  //myRaster.drawModel(bunny);
  
  myRaster.writeToPPM();
  
  

 // Triangle2D myTriangle(Vector2(2, 15), Vector2(72, 10), Vector2(45, 80), Red, Blue, Green);
  //myRaster.drawTriangle_Barycentric(myTriangle);
//myRaster.drawLine_DDA(4,89, 78,12, Black);

 //myRaster.drawLine_DDA_Interpolated(78,4,4,129, Green, Blue);
 /* Triangle3D t(Vector4(0,0,0,1), Vector4(40,0,0,1), Vector4(40,40, 0,1),Red,Blue,Green);
  Matrix4 m=RotateZ3D(-45.0);
  t.transform(m);
  myRaster.drawTriangle3D_Barycentric(t);
    myRaster.writeToPPM();

  cin.get();
  return 0;
  
  Model teapot= Model();
  teapot.readFromOBJFile("./teapot.obj", Red);
  Matrix4 m= Translate3D(50,50,0)* RotateZ3D(-45.0)* Scale3D(0.5,0.5, 0.5);
  teapot.transform(m);
  myRaster.drawModel(teapot);
  myRaster.writeToPPM();

  cin.get();
  return 0;
  */
}