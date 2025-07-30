#include "Common.h"

#include "Color.h"
#include "Light.h"
#include "Material.h"
#include "Point.h"
#include "Ray.h"
#include "Shape.h"
#include "Vector.h"

Color SKY_COLOR = Color(0, 0, 0);

Color trace(const Ray& r, const std::vector<Shape*> shapes, const std::vector<Light*> lights, int bounces, int samples) {
    Color ret = SKY_COLOR;
    double closestDist = -1;
    const Shape* intersected;
    Ray closest = Ray(Vector(0, 0, 0), Point(0, 0, 0));
    for (const Shape* shape : shapes) {
        Ray intersection = shape->intersection(Ray(r.getVector(), r.getPoint()));
        if (intersection.getVector().length()) {
            if (closestDist == -1 || intersection.getPoint().dist(r.getPoint()) < closestDist) {
                closestDist = intersection.getPoint().dist(r.getPoint());
                closest = intersection;
                intersected = shape;
            }
        }
    }
    ret = Color(0, 0, 0);
    if (closest.getVector().length()) {
        for (int i = 0; i < samples; i++) {
            ret = ret + intersected->getMaterial().renderColor(closest, lights, shapes, r.getPoint(), bounces) * (1.0 / (samples));
        }
    }
    return ret;
}

double getRand(double n) {
    return ((rand() / (double)RAND_MAX) * 2.0 - 1.0) * n;
}