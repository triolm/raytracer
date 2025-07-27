#include "Ray.h"

Ray::Ray(const Vector& v, const Point& p): vector(v), point(p) {}
const Vector& Ray::getVector() const{
    return vector;
}
const Point& Ray::getPoint() const{
    return point;
}