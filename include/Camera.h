#include "Point.h"
#include "Vector.h"
#include <vector>
class Image;
class Shape;
class Color;
class Light;

class Camera{
    private:
        Point position;
        Vector direction;

    public:
        Camera(Point pos, Vector dir);

        Point getPosition() const;
        Vector getDirection() const;

        Image render(int xres, int yres, double fov, const std::vector<Shape*> shapes, const std::vector<Light*> lights) const; 
        Color trace(const Vector& v, const std::vector<Shape*> shapes, const std::vector<Light*> lights) const; 
};

