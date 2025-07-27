#include "Light.h"
#include "Ray.h"
#include "Color.h"
#include "iostream"

Light::Light(const Point& position, Color color) : position(position), color(color) {};

double Light::getAngle(const Ray& intersection) const {
    Vector toLight = position - intersection.getPoint();
    return intersection.getVector().normalize().dot(toLight.normalize());
}
Color Light::getColor() const {
    return color;
}

const Point& Light::getPosition() const {
    return position;
};
