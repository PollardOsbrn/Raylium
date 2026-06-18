#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <iostream>
#include <random>

// Simple 3D vector class buat ray tracer
// gak pake template biar simpler

class Vec3 {
public:
    float e[3];

    Vec3() : e{0, 0, 0} {}
    Vec3(float x, float y, float z) : e{x, y, z} {}
    
    float x() const { return e[0]; }
    float y() const { return e[1]; }
    float z() const { return e[2]; }
    
    Vec3 operator-() const { return Vec3(-e[0], -e[1], -e[2]); }
    
    float operator[](int i) const { return e[i]; }
    float& operator[](int i) { return e[i]; }
    
    Vec3& operator+=(const Vec3& v) {
        e[0] += v.e[0]; e[1] += v.e[1]; e[2] += v.e[2];
        return *this;
    }
    
    Vec3& operator*=(float t) {
        e[0] *= t; e[1] *= t; e[2] *= t;
        return *this;
    }
    
    Vec3& operator/=(float t) {
        return *this *= 1.0f / t;
    }
    
    float length() const {
        return std::sqrt(length_squared());
    }
    
    float length_squared() const {
        return e[0]*e[0] + e[1]*e[1] + e[2]*e[2];
    }
    
    // hmm kadang random values ini gak normal distribution
    // but it works for our purposes
    
    static Vec3 random() {
        static std::mt19937 rng(42);
        static std::uniform_real_distribution<float> dist(0.0, 1.0);
        return Vec3(dist(rng), dist(rng), dist(rng));
    }
    
    static Vec3 random(float min, float max) {
        static std::mt19937 rng(42);
        static std::uniform_real_distribution<float> dist(0.0, 1.0);
        return Vec3(
            min + (max-min)*dist(rng),
            min + (max-min)*dist(rng),
            min + (max-min)*dist(rng)
        );
    }
};

// Operator overloading
inline Vec3 operator+(const Vec3& u, const Vec3& v) {
    return Vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline Vec3 operator-(const Vec3& u, const Vec3& v) {
    return Vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline Vec3 operator*(const Vec3& u, const Vec3& v) {
    return Vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline Vec3 operator*(float t, const Vec3& v) {
    return Vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

inline Vec3 operator*(const Vec3& v, float t) {
    return t * v;
}

inline Vec3 operator/(const Vec3& v, float t) {
    return (1.0f / t) * v;
}

inline float dot(const Vec3& u, const Vec3& v) {
    return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

inline Vec3 cross(const Vec3& u, const Vec3& v) {
    return Vec3(
        u.e[1] * v.e[2] - u.e[2] * v.e[1],
        u.e[2] * v.e[0] - u.e[0] * v.e[2],
        u.e[0] * v.e[1] - u.e[1] * v.e[0]
    );
}

inline Vec3 unit_vector(const Vec3& v) {
    return v / v.length();
}

inline std::ostream& operator<<(std::ostream& out, const Vec3& v) {
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

#endif
