#include "Color.h"

Color::Color(double r, double g, double b) : Vector(r > 1 ? 1: r, g > 1 ? 1: g, b > 1 ? 1 : b) {}

double Color::getR() const { return getX(); }
double Color::getG() const { return getY(); }
double Color::getB() const { return getZ(); }

Color Color::scale(double scalar) const {
    return Color(getX() * scalar, getY() * scalar, getZ() * scalar);
}

Color Color::operator+(const Color& c) const {
    return Color(getR() + c.getR(), getG() + c.getG(), getB() + c.getB());
}