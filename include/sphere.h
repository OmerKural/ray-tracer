#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"

class sphere : public hittable {
public:
    sphere(const point3& center, double radius) :
        center(center), radius(std::fmax(0, radius)) {}

    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        point3 C = center;
        point3 Q = r.origin();
        point3 d = r.direction();
        double a = dot(d, d);
        double b = -2.0 * dot((C - Q), d);
        double c = dot((C - Q), (C - Q)) - radius * radius;
        double discriminant = b * b - 4 * a * c;

        if (discriminant < 0) return false;

        double sqrtd = std::sqrt(discriminant);

        // choose root that is nearest & in the acceptable range
        double root = (-b - sqrtd) / (2.0 * a);
        if (!ray_t.surrounds(root)) {
            root = (-b + sqrtd) / (2.0 * a);
            if (!ray_t.surrounds(root))
                return false;
        }

        // store hit data
        rec.t = root;
        rec.p = r.at(rec.t);
        vec3 outward_normal = (rec.p - center) / radius;
        rec.set_face_normal(r, outward_normal);

        return true;
    }

private:
    point3 center;
    double radius;
};

#endif