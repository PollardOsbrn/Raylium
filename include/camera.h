#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "ray.h"
#include <random>

class Camera {
public:
    Vec3 origin;
    Vec3 lower_left_corner;
    Vec3 horizontal;
    Vec3 vertical;
    Vec3 u, v, w;
    float lens_radius;
    
    Camera() {}
    
    Camera(
        Vec3 lookfrom,
        Vec3 lookat,
        Vec3 vup,
        float vfov,           // vertical field of view (degrees)
        float aspect_ratio,
        float aperture,
        float focus_dist
    ) {
        float theta = vfov * M_PI / 180.0f;
        float h = std::tan(theta / 2.0f);
        float viewport_height = 2.0f * h;
        float viewport_width = aspect_ratio * viewport_height;
        
        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);
        
        origin = lookfrom;
        horizontal = focus_dist * viewport_width * u;
        vertical = focus_dist * viewport_height * v;
        lower_left_corner = origin - horizontal / 2.0f - vertical / 2.0f - focus_dist * w;
        
        lens_radius = aperture / 2.0f;
    }
    
    Ray get_ray(float s, float t) const {
        Vec3 rd = lens_radius * random_in_unit_disk();
        Vec3 offset = u * rd.x() + v * rd.y();
        
        return Ray(
            origin + offset,
            lower_left_corner + s * horizontal + t * vertical - origin - offset
        );
    }
    
private:
    static Vec3 random_in_unit_disk() {
        static std::mt19937 rng(42);
        static std::uniform_real_distribution<float> dist(-1.0, 1.0);
        
        Vec3 p;
        do {
            p = Vec3(dist(rng), dist(rng), 0);
        } while (p.length_squared() >= 1.0);
        return p;
    }
};

#endif
