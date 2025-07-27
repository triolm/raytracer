#include "Shape.h"
#include "Material.h"
#include "Ray.h"

#include "iostream"
#include <cmath>

Shape::Shape(const Material& material) : material(material) {}
const Material& Shape::getMaterial() const { return material; }

Sphere::Sphere(const Point& c, double r, const Material& mat) : Shape(mat), center(c), radius(r) {}

Triangle::Triangle(const Point& p1, const Point& p2, const Point& p3, const Material& mat) : Shape(mat), p1(p1), p2(p2), p3(p3) {};
Plane::Plane(const Point& p1, const Point& p2, const Point& p3, const Material& mat) : Shape(mat), p1(p1), p2(p2), p3(p3) {};

// double Sphere::distToLine(const Ray& r) const{
//     Vector hypot = (center - r.getPoint());
//     float theta = acos(hypot.normalize().dot(r.getVector().normalize()));
//     return sin(theta) * hypot.length();
// }

Ray Sphere::intersection(const Ray& r) const {
    Vector L = r.getPoint() - center;
    double b = 2.0 * L.dot(r.getVector().normalize());
    double c = L.dot(L) - radius * radius;
    double discr = (b * b - 4 * c);
    double scalarMinus = (-b - sqrt(discr)) / 2.0;
    double scalarPlus = (-b + sqrt(discr)) / 2.0;

    double scalar = 0;
    if (scalarMinus >= 0) {
        scalar = scalarMinus;
    }
    if (scalarPlus >= 0 && (scalar == 0 || scalarPlus < scalar)) {
        scalar = scalarPlus;
    }

    if (discr < 0 || scalar <= 0) {
        return Ray(Vector(0, 0, 0), center);
    }

    Point p = r.getPoint() + r.getVector().normalize() * scalar;
    Vector v = p - center;
    return Ray(v, p);
}

Ray Triangle::intersection(const Ray& r) const {
    Vector N = (p2 - p1).cross(p3 - p1).normalize();
    if (N.dot(r.getVector()) > 0) {
        N = N * -1;
    }

    double denom = N.dot(r.getVector());
    if (fabs(denom) < -1e-6) return Ray(Vector(0, 0, 0), p1);

    double D = -N.dot(p1 - Point(0, 0, 0));
    double t = -(N.dot(r.getPoint() - Point(0, 0, 0)) + D) / denom;

    if (t < 0) return Ray(Vector(0, 0, 0), p1);

    Point P = r.getPoint() + r.getVector() * t;

    double a = N.dot((p2 - p1).cross(P - p1));
    double b = N.dot((p3 - p2).cross(P - p2));
    double c = N.dot((p1 - p3).cross(P - p3));

    if ((a >= -1e-6 && b >= -1e-6 && c >= -1e-6) || (a <= 1e-6 && b <= 1e-6 && c <= 1e-6))
        return Ray(N, P);

    return Ray(Vector(0, 0, 0), P);
}

Ray Plane::intersection(const Ray& r) const {
    Vector N = (p2 - p1).cross(p3 - p1).normalize();
    if (N.dot(r.getVector()) > 0) {
        N = N * -1;
    }

    double denom = N.dot(r.getVector());
    if (fabs(denom) < -1e-6) return Ray(Vector(0, 0, 0), p1);

    double D = -N.dot(p1 - Point(0, 0, 0));
    double t = -(N.dot(r.getPoint() - Point(0, 0, 0)) + D) / denom;

    if (t < 0) return Ray(Vector(0, 0, 0), p1);

    Point P = r.getPoint() + r.getVector() * t;

    return Ray(N, P);
}
