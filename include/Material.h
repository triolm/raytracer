#pragma once

class Light;
class Shape;
class Ray;
class Point;

#include "Color.h"

class Material {
   private:
    Color c;

   public:
    Material(Color c);
    const Color& getBaseColor() const;
    const bool isBlocked(const Ray& intersection, const Light* l, const std::vector<Shape*>& shapes) const;
    virtual Color renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const = 0;
};

class Lambert : public Material {
    public:
    Lambert(Color c);
    Color renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const override;
};

class Phong : public Material {
    public:
    Phong(Color c);
    Color renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const override;
};
class Blinn : public Material {
    public:
    Blinn(Color c);
    Color renderColor(const Ray& intersection, const std::vector<Light*>& lights, const std::vector<Shape*>& shapes, const Point& eye) const override;
};
