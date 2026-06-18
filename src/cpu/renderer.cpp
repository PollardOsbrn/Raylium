#include "renderer.h"
#include "ray.h"
#include "sphere.h"
#include <cmath>
#include <random>
#include <omp.h>

// Global random state per thread - better than locking
static thread_local std::mt19937 tlrng(1234);
static thread_local std::uniform_real_distribution<float> tldist(0.0, 1.0);

inline float random_float() { return tldist(tlrng); }

Vec3 random_in_unit_sphere() {
    // rejection sampling - simple but works
    while (true) {
        Vec3 p = Vec3::random(-1, 1);
        if (p.length_squared() < 1) return p;
    }
}

Vec3 random_unit_vector() {
    return unit_vector(random_in_unit_sphere());
}

Vec3 random_in_hemisphere(const Vec3& normal) {
    Vec3 in_unit_sphere = random_in_unit_sphere();
    if (dot(in_unit_sphere, normal) > 0.0)
        return in_unit_sphere;
    else
        return -in_unit_sphere;
}

Vec3 reflect(const Vec3& v, const Vec3& n) {
    return v - 2 * dot(v, n) * n;
}

bool refract(const Vec3& v, const Vec3& n, float ni_over_nt, Vec3& refracted) {
    Vec3 uv = unit_vector(v);
    float dt = dot(uv, n);
    float discriminant = 1.0 - ni_over_nt * ni_over_nt * (1 - dt * dt);
    if (discriminant > 0) {
        refracted = ni_over_nt * (uv - n * dt) - n * std::sqrt(discriminant);
        return true;
    }
    return false;
}

float schlick(float cosine, float ior) {
    float r0 = (1 - ior) / (1 + ior);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
}

// Scatter ray based on material properties
bool scatter(const Ray& r_in, const HitRecord& rec, Vec3& attenuation, Ray& scattered) {
    switch (rec.mat.type) {
        case LAMBERTIAN: {
            Vec3 scatter_direction = rec.normal + random_unit_vector();
            if (scatter_direction.length_squared() < 0.001)
                scatter_direction = rec.normal;
            scattered = Ray(rec.point, scatter_direction);
            attenuation = rec.mat.albedo;
            return true;
        }
        case METAL: {
            Vec3 reflected = reflect(unit_vector(r_in.direction), rec.normal);
            scattered = Ray(rec.point, reflected + rec.mat.roughness * random_in_unit_sphere());
            attenuation = rec.mat.albedo;
            return dot(scattered.direction, rec.normal) > 0;
        }
        case DIELECTRIC: {
            attenuation = Vec3(1.0, 1.0, 1.0);
            float etai_over_etat = rec.front_face ? (1.0 / rec.mat.ior) : rec.mat.ior;
            
            Vec3 unit_direction = unit_vector(r_in.direction);
            float cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
            float sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);
            
            if (etai_over_etat * sin_theta > 1.0) {
                Vec3 reflected = reflect(unit_direction, rec.normal);
                scattered = Ray(rec.point, reflected);
                return true;
            }
            
            float reflect_prob = schlick(cos_theta, etai_over_etat);
            if (random_float() < reflect_prob) {
                Vec3 reflected = reflect(unit_direction, rec.normal);
                scattered = Ray(rec.point, reflected);
                return true;
            }
            
            Vec3 refracted;
            if (refract(unit_direction, rec.normal, etai_over_etat, refracted)) {
                scattered = Ray(rec.point, refracted);
            } else {
                Vec3 reflected = reflect(unit_direction, rec.normal);
                scattered = Ray(rec.point, reflected);
            }
            return true;
        }
        case EMISSIVE: {
            attenuation = rec.mat.emission;
            return false;  // stop bouncing
        }
    }
    return false;
}

Vec3 ray_color(const Ray& r, const std::vector<Sphere>& objects, int depth) {
    if (depth <= 0) return Vec3(0, 0, 0);
    
    HitRecord rec;
    float closest = 1000.0;
    bool hit_anything = false;
    HitRecord temp_rec;
    
    // check intersection with all objects - O(n) brute force
    // TODO: replace with BVH for better performance
    for (const auto& obj : objects) {
        if (obj.hit(r, 0.001, closest, temp_rec)) {
            hit_anything = true;
            closest = temp_rec.t;
            rec = temp_rec;
        }
    }
    
    if (hit_anything) {
        // Check if emissive (light source)
        if (rec.mat.type == EMISSIVE) {
            return rec.mat.emission * rec.mat.emission_strength;
        }
        
        Ray scattered;
        Vec3 attenuation;
        if (scatter(r, rec, attenuation, scattered)) {
            return attenuation * ray_color(scattered, objects, depth - 1);
        }
        return Vec3(0, 0, 0);
    }
    
    // Background gradient (sky)
    Vec3 unit_dir = unit_vector(r.direction);
    float t = 0.5f * (unit_dir.y() + 1.0f);
    return (1.0f - t) * Vec3(1.0, 1.0, 1.0) + t * Vec3(0.5, 0.7, 1.0);
}

void cpu_render(const Scene& scene, std::vector<Vec3>& framebuffer) {
    int w = scene.width;
    int h = scene.height;
    framebuffer.resize(w * h);
    
    printf("CPU rendering %dx%d with %d samples/pixel, max depth %d\n",
           w, h, scene.samples_per_pixel, scene.max_depth);
    
    #pragma omp parallel for schedule(dynamic, 16)
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            Vec3 pixel_color(0, 0, 0);
            
            for (int s = 0; s < scene.samples_per_pixel; s++) {
                float u = (i + random_float()) / (w - 1);
                float v = (j + random_float()) / (h - 1);
                Ray r = scene.camera.get_ray(u, v);
                pixel_color += ray_color(r, scene.objects, scene.max_depth);
            }
            
            framebuffer[j * w + i] = pixel_color / (float)scene.samples_per_pixel;
        }
    }
}
