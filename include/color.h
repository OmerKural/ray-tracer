#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"
#include <iostream>
#include <algorithm>

using color = vec3;

void write_color(std::ostream& out, const color& pixel_color) {
    double r = std::clamp(pixel_color.x(), 0.0, 0.999);
    double g = std::clamp(pixel_color.y(), 0.0, 0.999);
    double b = std::clamp(pixel_color.z(), 0.0, 0.999);

    // [0, 1] -> [0, 255]
    int rbyte = int(255 * r);
    int gbyte = int(255 * g);
    int bbyte = int(255 * b);

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif // COLOR_H
