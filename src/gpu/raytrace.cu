#include "renderer.h"
#include "ray.h"
#include "sphere.h"
#include <cuda_runtime.h>
#include <device_launch_parameters.h>

// Sama kayak CPU version tapi di-GPU-kan
// tiap thread ngerjain 1 pixel

__device__ float gpu_random(unsigned int& seed) {
    seed = seed * 1664525u + 1013904223u;
    return (seed & 0x00FFFFFF) / (float)0x01000000;
}

__device__ Vec3 gpu_random_in_unit_sphere(unsigned int& seed) {
    while (true) {
        Vec3 p(
            gpu_random(seed) * 2 - 1,
            gpu_random(seed) * 2 - 1,
            gpu_random(seed) * 2 - 1
        );
        if (p.length_squared() < 1) return p;
    }
}

__device__ Vec3 gpu_random_unit_vector(unsigned int& seed) {
    return unit_vector(gpu_random_in_unit_sphere(seed));
}

__device__ Vec3 gpu_random_in_hemisphere(const Vec3& normal, unsigned int& seed) {
    Vec3 in_unit = gpu_random_in_unit_sphere(seed);
    if (dot(in_unit, normal) > 0.0) return in_unit;
    return -in_unit;
}

__device__ bool gpu_refract(const Vec3& v, const Vec3& n, float ni_over_nt, Vec3& refracted) {
    Vec3 uv = unit_vector(v);
    float dt = dot(uv, n);
    float discriminant = 1.0 - ni_over_nt * ni_over_nt * (1 - dt * dt);
    if (discriminant > 0) {
        refracted = ni_over_nt * (uv - n * dt) - n * sqrtf(discriminant);
        return true;
    }
    return false;
}

__device__ float gpu_schlick(float cosine, float ior) {
    float r0 = (1 - ior) / (1 + ior);
    r0 = r0 * r0;
    return r0 + (1 - r0) * powf(1 - cosine, 5);
}

__device__ bool gpu_scatter(
    const Ray& r_in, const HitRecord& rec,
    Vec3& attenuation, Ray& scattered, unsigned int& seed
) {
    switch (rec.mat.type) {
        case LAMBERTIAN: {
            Vec3 dir = rec.normal + gpu_random_unit_vector(seed);
            if (dir.length_squared() < 0.001) dir = rec.normal;
            scattered = Ray(rec.point, dir);
            attenuation = rec.mat.albedo;
            return true;
        }
        case METAL: {
            Vec3 reflected = reflect(unit_vector(r_in.direction), rec.normal);
            scattered = Ray(rec.point, reflected + rec.mat.roughness * gpu_random_in_unit_sphere(seed));
            attenuation = rec.mat.albedo;
            return dot(scattered.direction, rec.normal) > 0;
        }
        case DIELECTRIC: {
            attenuation = Vec3(1, 1, 1);
            float etai_over_etat = rec.front_face ? (1.0 / rec.mat.ior) : rec.mat.ior;
            Vec3 unit_dir = unit_vector(r_in.direction);
            float cos_theta = fminf(dot(-unit_dir, rec.normal), 1.0);
            float sin_theta = sqrtf(1.0 - cos_theta * cos_theta);
            
            if (etai_over_etat * sin_theta > 1.0) {
                scattered = Ray(rec.point, reflect(unit_dir, rec.normal));
                return true;
            }
            
            float reflect_prob = gpu_schlick(cos_theta, etai_over_etat);
            if (gpu_random(seed) < reflect_prob) {
                scattered = Ray(rec.point, reflect(unit_dir, rec.normal));
                return true;
            }
            
            Vec3 refracted;
            if (gpu_refract(unit_dir, rec.normal, etai_over_etat, refracted))
                scattered = Ray(rec.point, refracted);
            else
                scattered = Ray(rec.point, reflect(unit_dir, rec.normal));
            return true;
        }
        case EMISSIVE: {
            attenuation = rec.mat.emission;
            return false;
        }
    }
    return false;
}

__device__ Vec3 gpu_trace(
    const Ray& r, const Sphere* objects, int num_objects, int depth, unsigned int& seed
) {
    if (depth <= 0) return Vec3(0, 0, 0);
    
    HitRecord rec;
    float closest = 1000.0;
    bool hit_anything = false;
    
    for (int i = 0; i < num_objects; i++) {
        HitRecord temp;
        if (objects[i].hit(r, 0.001, closest, temp)) {
            hit_anything = true;
            closest = temp.t;
            rec = temp;
        }
    }
    
    if (hit_anything) {
        if (rec.mat.type == EMISSIVE) {
            return rec.mat.emission * rec.mat.emission_strength;
        }
        
        Ray scattered;
        Vec3 attenuation;
        if (gpu_scatter(r, rec, attenuation, scattered, seed)) {
            return attenuation * gpu_trace(scattered, objects, num_objects, depth - 1, seed);
        }
        return Vec3(0, 0, 0);
    }
    
    Vec3 unit_dir = unit_vector(r.direction);
    float t = 0.5f * (unit_dir.y() + 1.0f);
    return (1.0f - t) * Vec3(1.0, 1.0, 1.0) + t * Vec3(0.5, 0.7, 1.0);
}

__global__ void render_kernel(
    Vec3* framebuffer, int width, int height,
    Camera cam, const Sphere* objects, int num_objects,
    int samples, int max_depth, Vec3 background
) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (x >= width || y >= height) return;
    
    unsigned int seed = x + y * width + blockIdx.x * blockDim.x;
    
    Vec3 color(0, 0, 0);
    for (int s = 0; s < samples; s++) {
        float u = (x + gpu_random(seed)) / (float)(width - 1);
        float v = (y + gpu_random(seed)) / (float)(height - 1);
        Ray r = cam.get_ray(u, v);
        color += gpu_trace(r, objects, num_objects, max_depth, seed);
    }
    
    framebuffer[y * width + x] = color / (float)samples;
}

void gpu_render(const Scene& scene, std::vector<Vec3>& framebuffer) {
    int w = scene.width;
    int h = scene.height;
    framebuffer.resize(w * h);
    
    printf("GPU rendering %dx%d with %d samples/pixel...\n", w, h, scene.samples_per_pixel);
    
    Vec3 *d_framebuffer;
    Sphere *d_objects;
    
    cudaMalloc(&d_framebuffer, w * h * sizeof(Vec3));
    cudaMalloc(&d_objects, scene.objects.size() * sizeof(Sphere));
    cudaMemcpy(d_objects, scene.objects.data(), scene.objects.size() * sizeof(Sphere), cudaMemcpyHostToDevice);
    
    dim3 block(16, 16);
    dim3 grid((w + 15) / 16, (h + 15) / 16);
    
    render_kernel<<<grid, block>>>(
        d_framebuffer, w, h,
        scene.camera, d_objects, (int)scene.objects.size(),
        scene.samples_per_pixel, scene.max_depth, scene.background
    );
    cudaDeviceSynchronize();
    
    cudaMemcpy(framebuffer.data(), d_framebuffer, w * h * sizeof(Vec3), cudaMemcpyDeviceToHost);
    
    cudaFree(d_framebuffer);
    cudaFree(d_objects);
}
