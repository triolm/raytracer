#include <vector>
#include <iostream>
#include <fstream>
#include "Shape.h"
#include "Material.h"
#include "Light.h"
#include "Point.h"
#include "Image.h"
#include "Camera.h"
#include <ctime>
using namespace std;

vector<Triangle> parseObj(string filename, const Material& m){
    vector<Triangle> triangles;
    vector<Point> points;
    ifstream obj(filename);

    char c;
    double x,y,z;
    size_t p1,p2,p3;
    string eat;
    while(obj){
        obj >> c;
        if(c == 'v'){
            obj >> x >> y >> z;
            points.emplace_back(x,z+10,y);  
        } else if(c == 'f'){
            obj >> p1 >> p2 >> p3;
            triangles.emplace_back(points[p1-1], points[p2-1], points[p3-1], m);  
        } else {
            getline(obj, eat);
        }
    }
    return triangles;
}


int main(){
    Blinn TURQOISE = Blinn(Color(0,.7,.7));
    Blinn BROWN = Blinn(Color(181.0/255.0,135.0/255.0,74.0/255.0));
    Lambert WHITE = Lambert(Color(1,1,1));

    Camera cam = Camera(Point(0,35,-150), Vector(0,0,1));
    vector<Shape*> shapes;

    // Sphere s1 = Sphere(Point(0,0,5), .5, GREEN);
    // shapes.push_back(&s1);
    // Sphere s2 = Sphere(Point(.5,.5,3), .1, RED);
    // shapes.push_back(&s2);
    // Triangle s3 = Triangle(Point(0,0,3), Point(.5,1,3), Point(1,0,3), RED);
    // shapes.push_back(&s3);

    vector<Triangle> tris = parseObj("assets/eevee.obj", BROWN);
    for (const Triangle& t : tris) {
        shapes.push_back(new Triangle(t)); // OK: heap allocation
    }

    vector<Light*> lights;
    Light l1 = Light(Point(100,100,-100), Color(0,0,1));
    Light l2 = Light(Point(-100,100,-100), Color(1,0,0));
    lights.push_back(&l1);
    lights.push_back(&l2);
    // Light l2 = Light(Point(-1,-1,5));
    // lights.push_back(&l2);

    shapes.push_back(new Plane(Point(1,10,0),Point(0,10,1),Point(1,10,1), WHITE));

    int WIDTH = 800;
    Image img = cam.render(WIDTH,(WIDTH*(9.0/16.0)),M_PI/3, shapes, lights);

    img.saveImage("out/" + std::to_string(std::time(nullptr)) + ".png");

    for (Shape* s : shapes)
        delete s;

}

