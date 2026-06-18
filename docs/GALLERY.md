# Raylium Gallery

## Render Samples

### Cornell Box

Classic rendering test scene:
- 3 spheres (diffuse blue, gold metal, glass)
- Large diffuse ground
- Area light source

### Metal Balls

Five metal spheres with increasing roughness (0.0 → 0.8):
- Shows how roughness affects reflection
- Smooth = mirror-like, rough = blurry

### Custom Scenes

Use `python/scene_builder.py` to generate random scenes:

```bash
python3 scene_builder.py --scene random --num 15 --output scene.json
```

## Technical Details

- **Rendering equation**: Monte Carlo path tracing
- **Light transport**: Unidirectional path tracing
- **Materials**: Lambertian (diffuse), Microfacet (metal), Dielectric (glass)
- **Sampling**: Uniform hemisphere + BRDF importance sampling
- **Anti-aliasing**: 4× MSAA via sub-pixel jitter
