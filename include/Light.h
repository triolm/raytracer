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
    virtual Point getPosition() const;
    Color getColor() const;
};


class Bulb: public Light{
    private:
    double radius;
    public:
    Bulb(const Point& position, Color color, double radius);
    Point getPosition() const;
};

