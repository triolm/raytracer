#include "Material.h"
#include "Shape.h"
#include "Ray.h"
#include "Light.h"
#include "iostream"
Material::Material(Color c) : c(c) {};

const Color& Material::getBaseColor() const {
    return c;
}

double AMBIENT_LIGHT = 0.1;

Lambert::Lambert(Color c) : Material(c) {}
Phong::Phong(Color c) : Material(c) {}
Blinn::Blinn(Color c) : Material(c) {}

const bool Material::isBlocked(const Ray& intersection, const Light* l, const std::vector<Shape*>& shapes) const {
    Vector toLight = l->getPosition() - intersection.getPoint();
    double distToLight = (l->getPosition() - intersection.getPoint()).length();
    for (const Shape* shape : shapes) {
        Ray toShape = shape->intersection(Ray(toLight, intersection.getPoint()));
        if (toShape.getVector().length()) {
            double distToShape = intersection.getPoint().dist(toShape.getPoint());
            if (distToShape < distToLight && distToShape > 1e-6) {
                return true;
            }
        }
    }
    return false;
}

Color Lambert::renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const {
    Color out = getBaseColor() * AMBIENT_LIGHT;
    for (const Light* l : lights) {
        if(isBlocked(intersection, l, shapes)) continue;
        double scalar = l->getAngle(intersection);
        if (scalar <= 0) continue;
        out = out + getBaseColor() * scalar* l->getColor();
    }
    return out;
}

Color Phong::renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const {
    Color out = getBaseColor() * AMBIENT_LIGHT;
    for (const Light* l : lights) {
        double scalar = l->getAngle(intersection);
        if (scalar <= 0) continue;
        out = out + getBaseColor() * scalar* l->getColor();

        Vector LDir = l->getPosition() - intersection.getPoint();
        LDir = LDir.normalize();
        Vector N = intersection.getVector().normalize();
        Vector R = (N * 2.0 * N.dot(LDir)) - LDir;
        double spec = std::max(0.0, R.dot((eye - intersection.getPoint()).normalize()));
        out = out + Color(1, 1, 1) * pow(spec, 10) * l->getColor() * .4;
    }
    return out;
}
Color Blinn::renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const {
    Color out = getBaseColor() * AMBIENT_LIGHT;
    for (const Light* l : lights) {
        double scalar = l->getAngle(intersection);
        if (scalar <= 0) continue;
        out = out + getBaseColor() * scalar* l->getColor();

        Vector LDir = l->getPosition() - intersection.getPoint();
        LDir = LDir.normalize();
        Vector N = intersection.getVector().normalize();
        // Vector R = (N * 2.0 * N.dot(LDir)) - LDir;
        Vector V = (eye - intersection.getPoint()).normalize();
        Vector H = (LDir + V).normalize();
        double spec = std::max(0.0, N.dot(H));
        out = out + Color(1, 1, 1) * pow(spec, 20) * l->getColor() * .5;
    }
    return out;
}