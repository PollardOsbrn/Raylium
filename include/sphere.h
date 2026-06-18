#ifndef SPHERE_H
#define SPHERE_H

#include "vec3.h"
#include "ray.h"

enum MaterialType {
    LAMBERTIAN,   // diffuse
    METAL,        // reflective
    DIELECTRIC,   // glass/refractive
    EMISSIVE      // light source
};

struct Material {
    MaterialType type;
    Vec3 albedo;       // base color
    float roughness;   // 0 = smooth, 1 = rough (for metal)
    float ior;         // index of refraction (for dielectric)
    Vec3 emission;     // emitted light (for emissive)
    float emission_strength;
};

struct HitRecord {
    float t;
    Vec3 point;
    Vec3 normal;
    Material mat;
    bool front_face;
    
    void set_face_normal(const Ray& r, const Vec3& outward_normal) {
        front_face = dot(r.direction, outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

class Sphere {
public:
    Vec3 center;
    float radius;
    Material mat;
    
    Sphere() {}
    Sphere(const Vec3& c, float r, const Material& m)
        : center(c), radius(r), mat(m) {}
    
    bool hit(const Ray& r, float t_min, float t_max, HitRecord& rec) const {
        Vec3 oc = r.origin - center;
        float a = r.direction.length_squared();
        float half_b = dot(oc, r.direction);
        float c = oc.length_squared() - radius * radius;
        float discriminant = half_b * half_b - a * c;
        
        if (discriminant < 0) return false;
        
        float sqrtd = std::sqrt(discriminant);
        float root = (-half_b - sqrtd) / a;
        
        if (root < t_min || root > t_max) {
            root = (-half_b + sqrtd) / a;
            if (root < t_min || root > t_max) return false;
        }
        
        rec.t = root;
        rec.point = r.at(root);
        Vec3 outward_normal = (rec.point - center) / radius;
        rec.set_face_normal(r, outward_normal);
        rec.mat = mat;
        
        return true;
    }
};

#endif
