#pragma once

#include "Point.h"
class Vector;
class Ray;

class Material;

class Shape{
    private: 
        const Material& material;
    public:
        virtual ~Shape() = default;
        Shape(const Material& material);
        // virtual bool intersects(const Ray& r) const = 0;
        virtual Ray intersection(const Ray& r) const = 0;
        // virtual const Point& getCenter() const = 0;
        virtual const Material& getMaterial() const;
};


class Sphere: public Shape {
    private:
        Point center;
        double radius;

    public:
        Sphere(const Point& c, double r, const Material& mat);

        // double distToLine(const Ray& r) const;

        // bool intersects(const Ray& r) const override;

        Ray intersection(const Ray& r) const override;
        // const Point& getCenter() const; 
};
class Triangle: public Shape {
    private:
        Point p1,p2,p3;

    public:
        Triangle(const Point& p1, const Point& p2, const Point& p3,  const Material& mat);

        Ray intersection(const Ray& r) const override;

};
class Plane: public Shape {
    private:
        Point p1,p2,p3;

    public:
        Plane(const Point& p1, const Point& p2, const Point& p3,  const Material& mat);

        Ray intersection(const Ray& r) const override;

};