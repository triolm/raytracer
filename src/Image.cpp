#include "Image.h"
#include "Color.h"
#include <vector>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

Image::Image(int w, int h):width(w), height(h) {
    pixels = new Color*[height];
    for (int i = 0; i < height; ++i) {
        pixels[i] = new Color[width];
    }

}

void Image::setPixel(int x, int y, const Color& color){
    pixels[y][x] = color;
}
const Color& Image::getPixel(int x, int y) const {
    return pixels[y][x];
}

Image::~Image() {
    for (int i = 0; i < height; ++i) {
        delete[] pixels[i];
    }
    delete[] pixels;
}

void Image::saveImage(const std::string& filename) const {
    std::vector<unsigned char> data(width * height * 3); // 3 bytes per pixel (RGB)

    // Flatten the 2D Color array into a 1D RGB array
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            const Color& c = getPixel(x,y);
            int idx = (y * width + x) * 3;
            data[idx + 0] = c.getR()*255;
            data[idx + 1] = c.getG()*255;
            data[idx + 2] = c.getB()*255;
        }

    // Save as PNG or JPG
    // if (filename.ends_with(".png")) {
    stbi_write_png(filename.c_str(), width, height, 3, data.data(), width * 3);
    // } else if (filename.ends_with(".jpg")) {
        // stbi_write_jpg(filename.c_str(), width, height, 3, data.data(), 100); // 100 = quality
    // }
}
