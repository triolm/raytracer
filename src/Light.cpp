#include "Light.h"
#include "Ray.h"
#include "Color.h"
#include "iostream"
#include "Common.h"

Light::Light(const Point& position, Color color) : position(position), color(color) {};
Bulb::Bulb(const Point& position, Color color, double radius):Light(position, color), radius(radius) {};

double Light::getAngle(const Ray& intersection) const {
    Vector toLight = position - intersection.getPoint();
    return intersection.getVector().normalize().dot(toLight.normalize());
}
Color Light::getColor() const {
    return color;
}

Point Light::getPosition() const {
    return position;
};

Point Bulb::getPosition() const {
    Vector vec = Vector(getRand(radius),getRand(radius),getRand(radius));
    return Light::getPosition() + vec;
};
