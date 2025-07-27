#pragma once

#include "Vector.h"

class Color: private Vector{
public:
    Color(double r=0, double g=0, double b=0);

    double getR() const;
    double getG() const;
    double getB() const;

    Color operator*(double scalar) const;
    Color operator*(Color other) const;

    Color operator+(const Color& c) const;
};