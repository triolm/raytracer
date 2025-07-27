#pragma once

class Vector;

class Point {
public:
    Point(double x, double y, double z);
    
    double getX() const;
    double getY() const;
    double getZ() const;

    Point operator+(const Vector& other) const;
    Vector operator-(const Point& other) const;

    double dist(const Point& other) const;

private:
    double x, y, z; 
};
