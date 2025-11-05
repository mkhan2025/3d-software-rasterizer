
#include "Model.h"

Model::Model()
{
    
    triangles.clear();
}

int Model::numTriangles()
{
   int size= (int)triangles.size();
  return size;
}

Triangle3D Model::operator[](int i)
{
    return triangles[i];
}
void Model::transform(Matrix4 transformMatrix)
{ 
    for(int i = 0; i<numTriangles(); i++)
    {
      if (triangles[i].shouldDraw==true)
      {
        triangles[i].transform(transformMatrix);
      } 
    }
}
void Model::readFromOBJFile(string filepath, Color pFillColor)
{
    ifstream objFile(filepath);
    if(objFile.is_open())
    {
        string line;
        vector<Vector4> vertex;
        while(getline(objFile, line))
        {
            vector<string> input;
            istringstream s(line);
            string myWord;
            while(getline(s, myWord, ' '))
            {
                input.push_back(myWord);
            }
            if(input[0] == "v")
            {
                vertex.push_back(Vector4(atof(input[1].c_str()), atof(input[2].c_str()), atof(input[3].c_str()), 1.0f));
            }
            else if(input[0] == "f")
            {
                if(input.size() == 4)
                {
                    Vector4 v1 = vertex[atoi(input[1].c_str())-1];
                    Vector4 v2 = vertex[atoi(input[2].c_str())-1];
                    Vector4 v3 = vertex[atoi(input[3].c_str())-1];
                    
                    triangles.push_back(Triangle3D(v1, v2, v3, pFillColor, pFillColor, pFillColor));
                }
                else if(input.size() == 5)
                {
                    Vector4 v1 = vertex[atoi(input[1].c_str())-1];
                    Vector4 v2 = vertex[atoi(input[2].c_str())-1];
                    Vector4 v3 = vertex[atoi(input[3].c_str())-1];
                    Vector4 v4 = vertex[atoi(input[4].c_str())-1];
                    
                    Triangle3D triangle1 = Triangle3D(v1, v2, v3, pFillColor, pFillColor, pFillColor);
                    Triangle3D triangle2 = Triangle3D(v1, v3, v4, pFillColor, pFillColor, pFillColor);
                    
                    triangles.push_back(triangle1);
                    triangles.push_back(triangle2);
                    
                }
            }
        }

        objFile.close();
    }
}
void Model::homogenize()
{
	for(int i = 0; i < triangles.size(); i++)
	{
		float clip = triangles[i].v1.w;

    
    triangles[i].v1.x = triangles[i].v1.x/clip;
    triangles[i].v1.y = triangles[i].v1.y/clip;
    triangles[i].v1.z = triangles[i].v1.z/clip;
    triangles[i].v1.w = 1;

    clip = triangles[i].v2.w;

    
    triangles[i].v2.x = triangles[i].v2.x/clip;
    triangles[i].v2.y = triangles[i].v2.y/clip;
    triangles[i].v2.z = triangles[i].v2.z/clip;
    triangles[i].v2.w = 1;

    clip = triangles[i].v3.w;

    
    triangles[i].v3.x = triangles[i].v3.x/clip;
    triangles[i].v3.y = triangles[i].v3.y/clip;
    triangles[i].v3.z = triangles[i].v3.z/clip;
    triangles[i].v3.w = 1;
  }
}

void Model::performBackfaceCulling(Vector4 eye, Vector4 spot){
  
  Vector4 look = spot - eye;
  
  for (int i = 0; i < triangles.size(); i++){
		Vector4 vect1 = triangles[i].v3 - triangles[i].v2;
		Vector4 vect2 = triangles[i].v1 - triangles[i].v2;
    
		Vector4 crossProduct = vect2.cross(vect1).normalize();
    
		if (crossProduct.dot(look) > 0.0){
		triangles[i].shouldDraw = false;

		}
	}
}

