#include "Point.h"
#include "Vector.h"

Point::Point(double x, double y, double z) : x(x), y(y), z(z) {}

double Point::getX() const { return x; }
double Point::getY() const { return y; }
double Point::getZ() const { return z; }

Point Point::operator+(const Vector& other) const {
    return Point(x + other.getX(), y + other.getY(), z + other.getZ());
}

Vector Point::operator-(const Point& other) const {
    return Vector(x - other.getX(), y - other.getY(), z - other.getZ());
}

double Point::dist(const Point& other) const {
    return (other-*this).length();
}