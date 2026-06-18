#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <cstring>
#include "renderer.h"
#include "scene.h"

extern bool create_test_scene(Scene&, const char*);

int main(int argc, char** argv) {
    std::cout << "=== Raylium v1.0 ===" << std::endl;
    std::cout << "GPU-Accelerated 3D Ray Tracer" << std::endl << std::endl;
    
    // Default params
    const char* scene_name = "cornell_box";
    const char* output_path = "output/render.ppm";
    int width = 800;
    int height = 600;
    int samples = 100;
    bool use_gpu = true;
    
    // Simple arg parsing
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--scene") == 0 && i+1 < argc)
            scene_name = argv[++i];
        else if (strcmp(argv[i], "--output") == 0 && i+1 < argc)
            output_path = argv[++i];
        else if (strcmp(argv[i], "--width") == 0 && i+1 < argc)
            width = std::stoi(argv[++i]);
        else if (strcmp(argv[i], "--height") == 0 && i+1 < argc)
            height = std::stoi(argv[++i]);
        else if (strcmp(argv[i], "--samples") == 0 && i+1 < argc)
            samples = std::stoi(argv[++i]);
        else if (strcmp(argv[i], "--cpu") == 0)
            use_gpu = false;
        else if (strcmp(argv[i], "--help") == 0) {
            std::cout << "Usage: raylium [options]\n\n"
                      << "  --scene <name>   Scene name (cornell_box, metal_balls)\n"
                      << "  --output <path>  Output PPM file\n"
                      << "  --width <n>      Image width\n"
                      << "  --height <n>     Image height\n"
                      << "  --samples <n>    Samples per pixel\n"
                      << "  --cpu           Use CPU renderer\n"
                      << "  --help           This help\n";
            return 0;
        }
    }
    
    // Setup scene
    Scene scene;
    scene.width = width;
    scene.height = height;
    scene.samples_per_pixel = samples;
    
    if (!create_test_scene(scene, scene_name)) {
        std::cerr << "Unknown scene: " << scene_name << std::endl;
        return 1;
    }
    
    std::cout << "Scene: " << scene_name << std::endl;
    std::cout << "Resolution: " << width << "x" << height << std::endl;
    std::cout << "Samples: " << samples << std::endl;
    std::cout << "Objects: " << scene.objects.size() << std::endl << std::endl;
    
    // Render
    std::vector<Vec3> framebuffer;
    auto start = std::chrono::high_resolution_clock::now();
    
    if (use_gpu) {
        #ifdef USE_CUDA
        std::cout << "Rendering with GPU (CUDA)..." << std::endl;
        gpu_render(scene, framebuffer);
        #else
        std::cout << "CUDA not available, falling back to CPU" << std::endl;
        cpu_render(scene, framebuffer);
        #endif
    } else {
        #ifdef _OPENMP
        std::cout << "Rendering with CPU (" << omp_get_max_threads() << " threads)..." << std::endl;
        #else
        std::cout << "Rendering with CPU..." << std::endl;
        #endif
        cpu_render(scene, framebuffer);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration<double>(end - start).count();
    std::cout << std::endl << "Render time: " << elapsed << " seconds" << std::endl;
    
    // Write PPM
    std::ofstream f(output_path);
    if (!f.is_open()) {
        std::cerr << "Can't write to " << output_path << std::endl;
        return 1;
    }
    f << "P3\n" << width << " " << height << "\n255\n";
    
    for (int j = height-1; j >= 0; j--) {
        for (int i = 0; i < width; i++) {
            auto& color = framebuffer[j * width + i];
            // Gamma correction (sqrt = gamma 2.0)
            int r = int(255.0 * std::sqrt(std::min(color.x(), 1.0f)));
            int g = int(255.0 * std::sqrt(std::min(color.y(), 1.0f)));
            int b = int(255.0 * std::sqrt(std::min(color.z(), 1.0f)));
            f << r << " " << g << " " << b << "\n";
        }
    }
    f.close();
    
    std::cout << "Output: " << output_path << std::endl;
    std::cout << "Done! Convert to PNG with: python3 python/convert.py --input " << output_path << std::endl;
    
    return 0;
}
