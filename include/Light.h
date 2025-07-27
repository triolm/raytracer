#pragma once

#include "Point.h"
class Ray;

class Light{
    private:
    Point position;
    double intensity;
    public:
    Light(const Point& position, double intensity);
    
    double getAngle(const Ray& intersection) const;
    const Point& getPosition() const;
    double getIntensity() const;
};

