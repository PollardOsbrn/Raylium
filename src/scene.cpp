#include "scene.h"
#include <cstring>
#include <cstdio>

// Scene loader - currently supports hardcoded test scenes
// JSON parser coming soon (or use python/scene_builder.py)

bool create_test_scene(Scene& scene, const char* name) {
    scene.max_depth = 10;
    scene.samples_per_pixel = 100;
    scene.width = 800;
    scene.height = 600;
    
    if (strcmp(name, "cornell_box") == 0 || strcmp(name, "default") == 0) {
        // Cornell box style scene
        scene.camera = Camera(
            Vec3(0, 1, 3),     // position
            Vec3(0, 0, -1),    // look at
            Vec3(0, 1, 0),     // up
            60,                 // fov
            800.0/600.0,       // aspect
            0.0,               // aperture (no DOF)
            3.0                // focus dist
        );
        
        // Ground
        scene.objects.push_back(Sphere(
            Vec3(0, -100.5, -1), 100,
            Material{LAMBERTIAN, Vec3(0.5, 0.5, 0.5), 0, 0, Vec3(0,0,0), 0}
        ));
        
        // Center sphere - diffuse
        scene.objects.push_back(Sphere(
            Vec3(0, 0, -1), 0.5,
            Material{LAMBERTIAN, Vec3(0.1, 0.2, 0.8), 0, 0, Vec3(0,0,0), 0}
        ));
        
        // Left sphere - metal
        scene.objects.push_back(Sphere(
            Vec3(-1.0, 0, -1), 0.5,
            Material{METAL, Vec3(0.8, 0.6, 0.2), 0.3, 0, Vec3(0,0,0), 0}
        ));
        
        // Right sphere - glass
        scene.objects.push_back(Sphere(
            Vec3(1.0, 0, -1), 0.5,
            Material{DIELECTRIC, Vec3(1,1,1), 0, 1.5, Vec3(0,0,0), 0}
        ));
        
        // Light source
        scene.objects.push_back(Sphere(
            Vec3(0, 1.2, -1), 0.2,
            Material{EMISSIVE, Vec3(0,0,0), 0, 0, Vec3(1, 1, 1), 15}
        ));
        
        return true;
    }
    
    if (strcmp(name, "metal_balls") == 0) {
        scene.camera = Camera(
            Vec3(0, 1, 4), Vec3(0, 0, 0), Vec3(0, 1, 0), 50,
            800.0/600.0, 0.1, 4.0
        );
        
        // Ground
        scene.objects.push_back(Sphere(
            Vec3(0, -100.5, 0), 100,
            Material{LAMBERTIAN, Vec3(0.5, 0.5, 0.5), 0, 0, Vec3(0,0,0), 0}
        ));
        
        // Bunch of metal spheres with varying roughness
        for (int i = 0; i < 5; i++) {
            scene.objects.push_back(Sphere(
                Vec3(-1.2 + i * 0.6, 0, -0.5), 0.4,
                Material{METAL, Vec3(random_float(), random_float(), random_float()),
                         i * 0.2, 0, Vec3(0,0,0), 0}
            ));
        }
        
        return true;
    }
    
    return false;
}
