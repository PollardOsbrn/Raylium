#ifndef RENDERER_H
#define RENDERER_H

#include "scene.h"
#include <vector>

void cpu_render(const Scene& scene, std::vector<Vec3>& framebuffer);

#ifdef USE_CUDA
void gpu_render(const Scene& scene, std::vector<Vec3>& framebuffer);
#endif

#endif
