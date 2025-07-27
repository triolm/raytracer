#include "Camera.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

#include "Image.h"
#include "Light.h"
#include "Material.h"
#include "Point.h"
#include "Ray.h"
#include "Shape.h"
#include "Vector.h"
using namespace std;

// Color SKY_COLOR = Color(.2,.4,.8);
Color SKY_COLOR = Color(0, 0, 0);

Camera::Camera(Point pos, Vector dir) : position(pos), direction(dir) {}

Point Camera::getPosition() const { return position; }
Vector Camera::getDirection() const { return direction; }

Image Camera::render(int xres, int yres, double fov, const vector<Shape*> shapes, const vector<Light*> lights) const {
    double angularStep = fov / xres;
    Image i = Image(xres, yres);
    for (int y = 0; y < yres; ++y) {
        for (int x = 0; x < xres; ++x) {
            double xRot = (y - yres / 2) * angularStep;
            double yRot = (x - xres / 2) * angularStep;
            Vector ray = direction.rotateX(xRot).rotateY(yRot);
            i.setPixel(x, y, trace(ray, shapes, lights));
        }
        if (y % 10 == 0) {
            cout << (1.0 * y) / yres << endl;
        }
    }
    return i;
}

Color Camera::trace(const Vector& v, const vector<Shape*> shapes, const vector<Light*> lights) const {
    Color ret = SKY_COLOR;
    double closestDist = -1;
    for (const Shape* shape : shapes) {
        Ray intersection = shape->intersection(Ray(v, position));
        if (intersection.getVector().length()) {
            if (closestDist == -1 || intersection.getPoint().dist(position) < closestDist) {
                ret = shape->getMaterial().renderColor(intersection, lights, shapes, position);
                closestDist = intersection.getPoint().dist(position);
            }
        }
    }
    return ret;
}
