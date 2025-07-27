#include "Color.h"

Color::Color(double r, double g, double b) : Vector(r > 1 ? 1: r, g > 1 ? 1: g, b > 1 ? 1 : b) {}

double Color::getR() const { return getX(); }
double Color::getG() const { return getY(); }
double Color::getB() const { return getZ(); }

Color Color::operator*(double scalar) const {
    return Color(getX() * scalar, getY() * scalar, getZ() * scalar);
}

Color Color::operator*(Color other) const {
    return Color(getX() * other.getX(), getY() * other.getY(), getZ() * other.getZ());
}


Color Color::operator+(const Color& c) const {
    return Color(getR() + c.getR(), getG() + c.getG(), getB() + c.getB());
}