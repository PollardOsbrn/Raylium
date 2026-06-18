#!/usr/bin/env python3
"""
Raylium Scene Builder — interactive scene generator
Bisa define scene via CLI atau load dari JSON.

Usage:
    python3 scene_builder.py --scene spheres --output scene.json
    python3 scene_builder.py --list
"""

import json
import argparse
import random

def create_cornell_box():
    return {
        "name": "cornell_box",
        "description": "Classic Cornell box scene",
        "camera": {
            "position": [0, 1, 3], "look_at": [0, 0, -1],
            "up": [0, 1, 0], "fov": 60, "aperture": 0.0, "focus_dist": 3.0
        },
        "objects": [
            {"type": "sphere", "center": [0, -100.5, -1], "radius": 100,
             "material": {"type": "lambertian", "albedo": [0.5, 0.5, 0.5]}},
            {"type": "sphere", "center": [0, 0, -1], "radius": 0.5,
             "material": {"type": "lambertian", "albedo": [0.1, 0.2, 0.8]}},
            {"type": "sphere", "center": [-1, 0, -1], "radius": 0.5,
             "material": {"type": "metal", "albedo": [0.8, 0.6, 0.2], "roughness": 0.3}},
            {"type": "sphere", "center": [1, 0, -1], "radius": 0.5,
             "material": {"type": "dielectric", "ior": 1.5}},
            {"type": "sphere", "center": [0, 1.2, -1], "radius": 0.2,
             "material": {"type": "emissive", "emission": [1, 1, 1], "intensity": 15}}
        ]
    }

def create_random_scene(num_spheres=10):
    """Bikin random scene buat testing"""
    scene = {
        "name": "random_scene",
        "description": f"Random scene with {num_spheres} objects",
        "camera": {
            "position": [0, 2, 5], "look_at": [0, 0, 0],
            "up": [0, 1, 0], "fov": 60, "aperture": 0.0, "focus_dist": 5.0
        },
        "objects": []
    }
    
    # ground
    scene["objects"].append({
        "type": "sphere", "center": [0, -1000, 0], "radius": 1000,
        "material": {"type": "lambertian", "albedo": [0.5, 0.5, 0.5]}
    })
    
    # random spheres
    materials = ["lambertian", "metal", "dielectric"]
    for i in range(num_spheres):
        mat_type = random.choice(materials)
        x = random.uniform(-3, 3)
        z = random.uniform(-2, 2)
        r = random.uniform(0.1, 0.4)
        
        obj = {
            "type": "sphere",
            "center": [x, r, z],
            "radius": r,
        }
        
        if mat_type == "lambertian":
            obj["material"] = {
                "type": "lambertian",
                "albedo": [random.random(), random.random(), random.random()]
            }
        elif mat_type == "metal":
            obj["material"] = {
                "type": "metal",
                "albedo": [random.random(), random.random(), random.random()],
                "roughness": random.uniform(0, 0.5)
            }
        else:
            obj["material"] = {
                "type": "dielectric",
                "ior": round(random.uniform(1.2, 2.5), 1)
            }
        
        scene["objects"].append(obj)
    
    return scene

def main():
    parser = argparse.ArgumentParser(description="Raylium Scene Builder")
    parser.add_argument("--scene", default="cornell_box", help="Scene template")
    parser.add_argument("--output", default="scene.json", help="Output file")
    parser.add_argument("--num", type=int, default=10, help="Num objects (random)")
    parser.add_argument("--list", action="store_true", help="List available scenes")
    args = parser.parse_args()
    
    if args.list:
        print("Available scenes:")
        print("  cornell_box  - Classic test scene")
        print("  random       - Random scene with N objects")
        return
    
    if args.scene == "cornell_box":
        scene = create_cornell_box()
    elif args.scene == "random":
        scene = create_random_scene(args.num)
    else:
        print(f"Unknown scene: {args.scene}")
        return
    
    with open(args.output, 'w') as f:
        json.dump(scene, f, indent=4)
    
    print(f"Scene saved to {args.output}")
    print(f"  Objects: {len(scene['objects'])}")
    print(f"  Camera: {scene['camera']['position']}")

if __name__ == "__main__":
    main()
