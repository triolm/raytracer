#pragma once

#include <iostream>

class Vector{
friend std::ostream& operator<<(std::ostream& os, const Vector& v);

public:
    Vector(double x=0, double y=0, double z=0);
    
    double getX() const;
    double getY() const;
    double getZ() const;

    Vector operator+(const Vector& other) const;

    Vector operator-(const Vector& other) const;

    Vector operator*(double scalar) const;

    double dot(const Vector& other) const;

    Vector normalize() const;

    Vector rotateX(double angle) const;
    Vector rotateY(double angle) const;
    Vector rotateZ(double angle) const;

    double length() const;

    Vector cross(const Vector& other) const;


private:
    double x, y, z; 
};