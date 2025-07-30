#include "Camera.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

#include "Common.h"
#include "Image.h"
#include "Light.h"
#include "Material.h"
#include "Point.h"
#include "Ray.h"
#include "Shape.h"
#include "Vector.h"
using namespace std;

// Color SKY_COLOR = Color(.2,.4,.8);
// Color SKY_COLOR = Color(0, 0, 0);

Camera::Camera(Point pos, Vector dir) : position(pos), direction(dir) {}

Point Camera::getPosition() const { return position; }
Vector Camera::getDirection() const { return direction; }

Image Camera::render(int xres, int yres, double fov, int sqrtSamples, const vector<Shape*> shapes, const vector<Light*> lights) const {
    double angularStep = fov / xres;
    Image i = Image(xres, yres);
    time_t t = std::time(0);
    for (int y = 0; y < yres; ++y) {
        for (int x = 0; x < xres; ++x) {
            Color pixel = Color(0, 0, 0);
            // for (int ySample = 0; ySample < sqrtSamples; ++ySample) {
            //     for (int xSample = 0; xSample < sqrtSamples; ++xSample) {
            double xRot = (y - yres / 2) * angularStep;
            //         xRot += (ySample - angularStep/2) * angularStep/sqrtSamples;
            double yRot = (x - xres / 2) * angularStep;
            // yRot += (xSample - angularStep/2) * angularStep/sqrtSamples;
            Vector ray = direction.rotateX(xRot).rotateY(yRot);

            pixel = pixel + trace(Ray(ray, position), shapes, lights, 1,sqrtSamples * sqrtSamples); //* (1.0 / (sqrtSamples * sqrtSamples));
            // }
            // }
            i.setPixel(x, y, pixel);
        }
        if (y % 10 == 0) {
            // cout << (1.0 * y) / yres << endl;
            time_t newT = std::time(0);
            cout << y*100/yres << "%\ttime left: " << (newT - t) * ((yres-y)/10.0) << "s" << endl;
            t = newT;
        }
    }
    return i;
}
