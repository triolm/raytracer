#pragma once

#include <vector>
class Ray;
class Shape;
class Light;
class Color;

Color trace(const Ray& r, const std::vector<Shape*> shapes, const std::vector<Light*> lights, int bounces, int samples);

double getRand(double n);
