#ifndef VEC3_H
#define VEC3_H

#include <math.h>
#include <iostream>

class vec3 {
public:
    double e[3];

    vec3() : e{ 0,0,0 } {};
    vec3(double n) : e{ n, n, n } {};
    vec3(double e1, double e2, double e3) : e{ e1, e2, e3 } {};

    double x() const {
        return e[0];
    }
    double y() const {
        return e[1];
    }
    double z() const {
        return e[2];
    }

    const vec3 operator-() { return vec3(-e[0], -e[1], -e[2]); }
    double operator[] (int i) const { return e[i]; }
    double& operator[] (int i) { return e[i]; }

    vec3& operator+= (const vec3& e1) {
        e[0] += e1[0];
        e[1] += e1[1];
        e[2] += e1[2];
        return *this;
    }

    vec3& operator*= (double n) {
        e[0] *= n;
        e[1] *= n;
        e[2] *= n;
        return *this;
    }

    vec3& operator/= (double n) {
        return *this *= (1 / n);
    }

    double length() const {
        return std::sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
    }
};

using point3 = vec3;

// Utilities

inline std::ostream& operator<<(std::ostream out, const vec3 &v) {
    return out << v[0] << ' ' << v[1] << ' ' << v[2];
}

inline vec3 operator+(const vec3& v1, const vec3& v2) {
    return vec3(v1[0] + v2[0], v1[1] + v2[1], v1[2] + v2[2]);
}

inline vec3 operator-(const vec3& v1, const vec3& v2) {
    return vec3(v1[0] - v2[0], v1[1] - v2[1], v1[2] - v2[2]);
}

inline vec3 operator-(const vec3& v) {
    return vec3(0) - v;
}

inline vec3 operator*(const vec3& v1, const vec3& v2) {
    return vec3(v1[0] * v2[0], v1[1] * v2[1], v1[2] * v2[2]);
}

inline vec3 operator*(const vec3& v, double n) {
    return vec3(n * v[0], n * v[1], n * v[2]);
}

inline vec3 operator*(double n, const vec3& v) {
    return vec3(n * v[0], n * v[1], n * v[2]);
}

inline vec3 operator/(const vec3& v, double n) {
    return vec3(v[0] / n, v[1] / n, v[2] / n);
}

inline double dot(const vec3& v1, const vec3& v2) {
    return (v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2]);
}

inline vec3 cross(const vec3& v1, const vec3& v2) {
    return vec3(
        v1.e[1] * v2.e[2] - v1.e[2] * v2.e[1],
        v1.e[2] * v2.e[0] - v1.e[0] * v2.e[2],
        v1.e[0] * v2.e[1] - v1.e[1] * v2.e[0]
    );
}

inline vec3 unit_vector(const vec3& v) {
    return v / v.length();
}

#endif // VEC3_H
