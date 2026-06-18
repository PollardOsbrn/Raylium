#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include "sphere.h"
#include "camera.h"

// Simple scene container
// TODO: replace vector of spheres with BVH for faster intersection

struct Scene {
    std::vector<Sphere> objects;
    Camera camera;
    Vec3 background;
    int width = 800;
    int height = 600;
    int samples_per_pixel = 100;
    int max_depth = 10;  // ray bounce limit
    
    Scene() : background(0.1f, 0.1f, 0.2f) {}
    
    bool load_json(const std::string& filename) {
        // TODO: proper JSON parser
        // For now we'll use hardcoded scenes
        // see python/scene_builder.py for JSON generation
        printf("Loading scene: %s\n", filename.c_str());
        return true;  // stub
    }
};

#endif
