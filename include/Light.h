#pragma once

#include "Point.h"
#include "Color.h"
class Ray;

class Light{
    private:
    Point position;
    Color color;
    public:
    Light(const Point& position, Color color);
    
    double getAngle(const Ray& intersection) const;
    const Point& getPosition() const;
    Color getColor() const;
};

