#include "../include/vec3.h"
#include "../include/ray.h"
#include "../include/color.h"

#include <iostream>

double hit_sphere(const point3& center, double radius, const ray& r) {
    point3 C = center;
    point3 Q = r.origin();
    point3 d = r.direction();
    double a = dot(d, d);
    double b = -2.0 * dot((C - Q), d);
    double c = dot((C - Q), (C - Q)) - radius * radius;
    double discriminant = b * b - 4 * a * c;
    if (discriminant >= 0) {
        // t's will always be > 0 since the rays are towards the sphere
        return (-b - std::sqrt(discriminant)) / (2.0 * a); // min(t1, t2) since we have + or - discriminant
    }
    else return -1;
}

color ray_color(const ray& r) {
    double radius = 0.5;
    point3 center = point3(0, 0, -1);
    double t = hit_sphere(center, radius, r);
    if (t > 0) {
        point3 P = r.at(t); // ray hit point to the sphere
        vec3 n = (P - center) / radius; // surface normal to the hit point
        return 0.5*color(n.x()+1, n.y()+1, n.z()+1);
    }

    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5 * (unit_direction.y() + 1.0); // [-1, 1] -> [0, 1]
    color white = color(1.0);
    color blue = color(0.5, 0.7, 1.0);
    return a * blue + (1.0 - a) * white;
}

int main()
{
    // Image

    double aspect_ratio = 16.0 / 9.0;

    int image_width = 400;
    int image_height = std::max(1, int(image_width / aspect_ratio));

    // Camera
    
    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width = viewport_height * (double(image_width) / double(image_height));
    point3 camera_center = point3(0);

    vec3 viewport_u = vec3(viewport_width, 0, 0); // +x
    vec3 viewport_v = vec3(0, -viewport_height, 0); // -y

    vec3 pixel_delta_u = viewport_u / image_width;
    vec3 pixel_delta_v = viewport_v / image_height;

    point3 viewport_upper_left = camera_center 
                               - vec3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2; // -z

    point3 pixel00_loc = viewport_upper_left + .5 * (pixel_delta_u + pixel_delta_v);

    // Render

    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines Remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            point3 pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);

            // r: camera center (constant) -> pixel center (ij)
            vec3 ray_direction = pixel_center - camera_center;
            ray r(camera_center, ray_direction);

            auto pixel_color = color(ray_color(r));
            write_color(std::cout, pixel_color);
        }
    }
    

    std::clog << "\rDone.                     \n";

    return 0;
}
