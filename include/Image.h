#pragma once

#include <string>

class Color;

class Image {
   private:
    int width;
    int height;
    Color** pixels;

   public:
    Image(int w, int h);

    void setPixel(int x, int y, const Color& color);
    const Color& getPixel(int x, int y) const;

    ~Image();

    void saveImage(const std::string& filename) const;
};
