#include "Vector.h"
#include "iostream"
#include <cmath>
using namespace std;

Vector::Vector(double x, double y, double z) : x(x), y(y), z(z) {}

double Vector::getX() const { return x; }
double Vector::getY() const { return y; }
double Vector::getZ() const { return z; }

Vector Vector::operator+(const Vector& other) const {
    return Vector(x + other.x, y + other.y, z + other.z);
}

Vector Vector::operator-(const Vector& other) const {
    return Vector(x - other.x, y - other.y, z - other.z);
}

Vector Vector::operator*(double scalar) const {
    return Vector(x * scalar, y * scalar, z * scalar);
}

double Vector::dot(const Vector& other) const {
    return x * other.x + y * other.y + z * other.z;
}

double Vector::length() const {
    return sqrt(x * x + y * y + z * z);
}

Vector Vector::normalize() const {
    double len = length();
    if (len == 0) return Vector(0,0,0);
    return Vector(x / len, y / len, z / len);
}

Vector Vector::rotateX(double angle) const {
    return Vector(x, y*cos(angle) - z*sin(angle), y*sin(angle) + z*cos(angle));
} 

Vector Vector::rotateY(double angle) const {
    return Vector(x*cos(angle)+ z*sin(angle),y, z*cos(angle) - x*sin(angle));
} 

Vector Vector::rotateZ(double angle) const {
    return Vector(x*cos(angle) - y*sin(angle), x*sin(angle) + y*cos(angle), z);
} 

Vector Vector::cross(const Vector& other) const {
        return Vector(
            y * other.getZ() - z * other.getY(),
            z * other.getX() - x * other.getZ(),
            x * other.getY() - y * other.getX()
        );
    }

ostream& operator<<(ostream& os, const Vector& v){
    cout << v.getX() << " " << v.getY() << " " << v.getZ();
    return os;
}

