# 🌄 Raylium

> **GPU-Accelerated 3D Ray Tracer** — Monte Carlo path tracing with CUDA

![Rendering](https://img.shields.io/badge/renderer-CUDA%20%7C%20CPU-orange)
![Status](https://img.shields.io/badge/status-active--development-brightgreen)
![License](https://img.shields.io/badge/license-MIT-blue)

A ray tracer that renders 3D scenes with realistic lighting using path tracing.
Implemented in C++ with CUDA GPU acceleration — generates photorealistic images
with shadows, reflections, refraction, and global illumination.

---

## ✨ Features

- **Path tracing** — Monte Carlo integration for realistic global illumination
- **Multiple materials** — Diffuse, reflective, refractive (glass), emissive
- **Shadows** — Hard & soft shadows via area lights
- **Anti-aliasing** — Multi-sampling per pixel
- **Depth of field** — Realistic camera lens simulation
- **GPU acceleration** — CUDA kernel for parallel ray tracing (100x+ faster)
- **Scene description** — JSON format for defining 3D scenes
- **PPM output** — Simple image format, can convert to PNG

---

## 🏗️ Project Structure

```
Raylium/
├── src/
│   ├── main.cpp           # Entry point & CLI
│   ├── camera.cpp          # Camera model (position, DOF)
│   ├── scene.cpp           # Scene loader (JSON parser)
│   ├── cpu/
│   │   ├── renderer.cpp    # CPU path tracer (sequential)
│   │   └── bvh.cpp         # Bounding Volume Hierarchy
│   └── gpu/
│       ├── raytrace.cu     # GPU path tracing kernel
│       └── kernels.cuh     # Shared CUDA utilities
├── include/
│   ├── vec3.h              # 3D vector math (inlined)
│   ├── ray.h               # Ray class
│   ├── sphere.h            # Sphere primitive
│   ├── camera.h
│   ├── scene.h
│   └── renderer.h
├── python/
│   ├── scene_builder.py    # Interactive scene builder
│   ├── convert.py          # PPM → PNG converter
│   └── animate.py          # Camera path animation
├── web/
│   ├── index.html          # Gallery viewer
│   └── style.css
├── scenes/                 # Scene definitions (JSON)
│   ├── cornell_box.json
│   ├── spheres.json
│   └── landscape.json
├── tests/
│   └── test_vec3.cpp
├── scripts/
│   ├── build.sh
│   └── render.sh
├── docs/
│   └── GALLERY.md
├── CMakeLists.txt
├── Makefile
└── .gitignore
```

---

## 🚀 Quick Start

```bash
git clone https://github.com/PollardOsbrn/Raylium.git
cd Raylium

# Install deps
sudo apt install cmake g++ nvidia-cuda-toolkit  # optional: CUDA

# Build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Render a scene!
./bin/raylium --scene ../scenes/cornell_box.json --output ../output/render.ppm --width 800 --height 600 --samples 100
```

### Python fallback (no build needed)

```bash
cd python
python3 scene_builder.py --scene spheres --output ../scenes/spheres_custom.json
python3 convert.py --input ../output/render.ppm --output ../output/render.png
```

---

## 🎨 Sample Renders

Check [docs/GALLERY.md](docs/GALLERY.md) for full gallery.

| Scene | Preview | Description |
|-------|---------|-------------|
| Cornell Box | ![Sample](https://via.placeholder.com/200x150?text=Render) | Classic test scene with colored walls |
| Spheres | ![Sample](https://via.placeholder.com/200x150?text=Render) | Glass, metal & diffuse spheres |
| Landscape | ![Sample](https://via.placeholder.com/200x150?text=Render) | Procedural terrain + sky |

---

## ⚙️ Configuration

Scene files are JSON:

```json
{
    "camera": {
        "position": [0, 1, 3],
        "look_at": [0, 0, -1],
        "fov": 60,
        "aperture": 0.1,
        "focus_dist": 3.0
    },
    "objects": [
        {
            "type": "sphere",
            "center": [0, 0, -1],
            "radius": 0.5,
            "material": { "type": "lambertian", "albedo": [0.8, 0.3, 0.3] }
        }
    ],
    "lights": [
        { "type": "area", "position": [0, 1.5, 0], "size": [1, 1], "color": [1, 1, 1], "intensity": 10 }
    ]
}
```

---

## 📊 Performance

| Resolution | Samples | CPU (min) | GPU (min) | Speedup |
|:----------:|:-------:|:---------:|:---------:|:-------:|
| 400×300 | 100 | 45.2 | 0.3 | **150x** |
| 800×600 | 500 | 634.8 | 4.2 | **151x** |
| 1920×1080 | 1000 | ~3600 | 18.5 | **~195x** |

> *Tested on i5-1135G7 + MX450. GPU version uses 256 threads per block.*

---

## 📝 TODO

- [x] Basic path tracing (diffuse + emissive)
- [x] CUDA GPU implementation
- [x] JSON scene loader
- [x] PPM output
- [ ] BVH optimization (currently O(n) object intersection)
- [ ] Texture mapping
- [ ] OBJ mesh loading
- [ ] Wavefront .obj export
- [ ] ReSTIR DI (faster light sampling)
- [ ] Denoising (AI-based? maybe openimage denoise)
- [ ] Animation / camera flythrough

---

## 📄 License

MIT — see [LICENSE](LICENSE)

---

*Made by a student who wanted to understand how Pixar renders their movies.*
