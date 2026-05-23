# CSE 410 — Computer Graphics Sessional

Three assignments that trace the full graphics pipeline from immediate-mode OpenGL to software rasterization to recursive ray tracing. Everything here is written from scratch — no scene graphs, no shader abstractions, no hand-holding from third-party engines.

---

## Offline 1 — Rigid Body Ball Simulation

A beach ball bouncing inside a walled room. Not the toy physics kind — this uses proper impulse-based collision response with rotational dynamics.

The ball has mass, moment of inertia (solid sphere, `I = 2/5 mr²`), and both linear and angular velocity. On collision, the engine decomposes the relative contact velocity into normal and tangential components, applies a coefficient of restitution for the bounce, and uses Coulomb friction (`μ = 0.2`) to generate torque via impulse. When the ball settles on the floor, it transitions into a rolling regime where slip velocity is tracked and friction decelerates both the linear and angular motion until pure rolling is achieved.

**What you'll see:** A six-colored beach ball (red, yellow, green, blue, orange, white quad strips) bouncing off checkerboard floors and yellow/gray walls, with a toggleable velocity arrow. Camera orbits freely with 6-DOF controls.

**Controls:** `1-6` rotate view, arrow keys pan, PgUp/PgDn move vertically, `W/S` move along Z, `Space` pause, `R` reset with random position/velocity, `V` toggle velocity arrow, `+/-` adjust launch speed.

## Offline 2 — Software 3D Rendering Pipeline

A from-scratch implementation of the classic graphics pipeline — the kind of thing GPUs do in hardware, but done entirely in software on the CPU. No OpenGL calls here.

The pipeline runs in three stages:

1. **Model Transformation** — Reads a scene description and applies push/pop matrix stacks for hierarchical transforms (translation, scaling, Rodrigues' rotation around arbitrary axes). Outputs transformed triangle vertices.

2. **View Transformation** — Builds the view matrix from eye/lookAt/up vectors using the standard look-at construction, then applies it to bring everything into camera space.

3. **Projection & Rasterization** — Applies the perspective projection matrix, then rasterizes the resulting triangles using scanline conversion with a Z-buffer for hidden surface removal. Each triangle gets a random color. Outputs a BMP image and the Z-buffer values.

The rotation implementation uses Rodrigues' formula: rotating each standard basis vector around the given axis, then constructing the rotation matrix from the rotated basis. The triangle rasterizer walks scanlines, finds edge intersections, and interpolates Z linearly across the span.

## Offline 3 — Recursive Ray Tracer

The main event. A full Whitted-style recursive ray tracer with the Phong illumination model.

**Object intersection:**
- **Spheres** — Standard quadratic equation from ray origin offset
- **Triangles** — Möller-Trumbore algorithm (barycentric coordinate test)
- **General quadric surfaces** — The full implicit equation `Ax² + By² + Cz² + Dxy + Exz + Fyz + Gx + Hy + Iz + J = 0`, with axis-aligned box clipping to carve out finite shapes
- **Floor** — Infinite plane intersection at z=0, bounded to floor width

**Lighting:** Ambient + Lambertian diffuse + Phong specular, with shadow rays cast toward each light source to check for occlusion. Both point lights and spotlights (with angular cutoff) are supported.

**Reflection:** Recursive ray spawning with configurable recursion depth. Each reflective surface spawns a new ray and blends the reflected color based on the reflection coefficient.

**Texture mapping:** The floor tiles can be textured using a wood texture loaded via `stb_image`. UV coordinates are computed per-tile and sampled with nearest-neighbor filtering. If the texture file is missing, it falls back to the classic checkerboard.

The OpenGL window serves as a real-time preview — move the camera around, then press `0` to trigger a full ray-traced capture of the current viewpoint. Output is saved as a BMP.

---

## Building

All projects use `g++`. OpenGL assignments link against `-lfreeglut -lopengl32 -lglu32` (MinGW on Windows). The pipeline (Offline 2) is pure C++ with no external dependencies beyond the bitmap library.

```bash
# Offline 1
cd "Offline 1/2005100"
./run.sh ball.cpp

# Offline 2
cd "Offline 2/Offline 2"
g++ 2005100.cpp -o pipeline && ./pipeline

# Offline 3
cd "Offline 3/2005100"
g++ 2005100_main.cpp -o ray -lopengl32 -lglu32 -lfreeglut && ./ray
```

## Dependencies

- OpenGL / GLUT (freeglut)
- `stb_image.h` (single-header, included in repo)
- `bitmap_image.hpp` (single-header BMP library, included in repo)
