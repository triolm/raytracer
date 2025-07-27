#include "Light.h"
#include "Ray.h"
#include "Color.h"
#include "iostream"

Light::Light(const Point& position, double intensity) : position(position), intensity(intensity) {};

double Light::getAngle(const Ray& intersection) const {
    Vector toLight = position - intersection.getPoint();
    return intersection.getVector().normalize().dot(toLight.normalize());
}
double Light::getIntensity() const {
    return intensity;
}

const Point& Light::getPosition() const {
    return position;
};
