#pragma once

#include "Vector.h"
#include "Point.h"

class Ray{
private:
    Vector vector;
    Point point;
public:
    Ray(const Vector& v, const Point& p);
    const Vector& getVector() const;
    const Point& getPoint() const;
};