# TinyCarRenderer

TinyCarRenderer is a small CPU-based software renderer written in C++ and SDL3.

The project was built step by step to understand how a basic 3D rendering pipeline works without relying on a graphics engine or GPU rendering API for the actual rasterization.

The renderer loads `.obj` models, transforms them into camera space, projects them onto the screen, rasterizes triangles into a framebuffer, performs depth testing and back-face culling, and applies directional lighting using interpolated vertex normals.

---

## Features

- SDL3 window and framebuffer output
- Manual pixel drawing
- Line drawing and clipping
- Triangle rasterization
- 2D and 3D vector math
- 4x4 transformation matrices
- Model transformations
- View / camera transformations
- Perspective projection
- Perspective divide
- NDC to screen coordinate conversion
- Back-face culling
- Depth buffering
- OBJ model loading
- Polygon triangulation using triangle fans
- Generated smooth vertex normals
- OBJ `vn` normal support
- Smooth per-pixel directional lighting
- Automatic fallback to generated normals when OBJ normals are unavailable

---

## Rendering Pipeline

```text
OBJ model
    |
    v
Load vertices / faces / normals
    |
    v
Create triangles
    |
    v
Model transformation
    |
    v
View transformation
    |
    v
Projection transformation
    |
    v
Perspective divide
    |
    v
NDC coordinates
    |
    v
Screen coordinates
    |
    v
Back-face culling
    |
    v
Triangle rasterization
    |
    v
Depth test
    |
    v
Per-pixel lighting
    |
    v
Framebuffer
    |
    v
SDL texture
    |
    v
Screen
```

---

## OBJ Loading

The renderer supports OBJ vertex positions:

```obj
v 1.0 0.0 0.0
```

OBJ normals:

```obj
vn 0.0 1.0 0.0
```

and face formats such as:

```obj
f 1 2 3
```

```obj
f 1//1 2//1 3//1
```

```obj
f 1/4/1 2/5/1 3/6/1
```

Texture-coordinate indices are currently ignored.

Faces containing more than three vertices are converted into triangles using triangle-fan triangulation.

For example:

```obj
f 1 2 3 4
```

becomes:

```text
triangle 1: 1 2 3
triangle 2: 1 3 4
```

---

## Normals and Smooth Shading

If an OBJ contains `vn` normals, TinyCarRenderer uses those normals.

This allows models to preserve intentionally sharp or smooth edges.

If OBJ normals are not available, the renderer generates smooth vertex normals.

For each triangle:

```text
AB = B - A
AC = C - A

faceNormal = AB × AC
```

The face normal is accumulated into each vertex used by the triangle:

```text
vertexNormal[A] += faceNormal
vertexNormal[B] += faceNormal
vertexNormal[C] += faceNormal
```

After all faces have been processed, the accumulated vertex normals are normalized.

During rasterization, the three vertex normals are interpolated across the triangle using barycentric weights:

```text
pixelNormal =
    weightA * normalA +
    weightB * normalB +
    weightC * normalC
```

The interpolated normal is normalized and used for lighting.

---

## Lighting

TinyCarRenderer uses simple directional diffuse lighting.

For every pixel:

```text
brightness = pixelNormal · lightDirection
```

Negative brightness values are clamped to zero.

A small ambient term is added so surfaces facing away from the light are not completely black.

The resulting brightness controls the red intensity of the rendered pixel.

---

## Depth Buffer

Each screen pixel has a corresponding depth value.

The depth of a pixel inside a triangle is interpolated from the three triangle vertex depths:

```text
depth =
    weightA * depthA +
    weightB * depthB +
    weightC * depthC
```

A pixel is drawn only if its depth is closer than the depth already stored in the depth buffer.

This prevents hidden surfaces from appearing through objects.

---

## Back-Face Culling

A triangle normal is calculated in view space:

```text
AB = B - A
AC = C - A

normal = AB × AC
```

A direction from the triangle toward the camera is then calculated:

```text
toCamera = cameraPosition - A
```

The dot product determines whether the triangle faces the camera:

```text
facing = normal · toCamera
```

Triangles facing away from the camera are skipped.

---

## Model, View, and Projection

### Model Matrix

The model matrix positions and rotates the object in the world.

```text
local vertex
    ↓
model matrix
    ↓
world position
```

### View Matrix

The view matrix transforms the world relative to the camera.

```text
world position
    ↓
view matrix
    ↓
view-space position
```

### Projection Matrix

The perspective projection matrix converts the 3D view-space point into clip space.

After projection, the coordinates are divided by `w`:

```text
x = x / w
y = y / w
z = z / w
```

This produces perspective, causing distant objects to appear smaller.

The resulting coordinates are then converted from normalized device coordinates into screen pixels.

---

## Building

Requirements:

- C++
- CMake
- Ninja
- SDL3

Build:

```bash
cmake -S . -B build
cmake --build build
```

Run on Windows PowerShell:

```powershell
.\build\TinyCarRenderer.exe
```

---

## Controls

- `ESC` - Exit
- Close window - Exit

The demo model automatically rotates around the Y axis.

---

## Current Limitations

TinyCarRenderer does not currently implement:

- Texture sampling
- UV rendering
- Material files
- Near-plane triangle clipping
- Perspective-correct attribute interpolation
- Shadows
- Specular lighting
- Skeletal animation
- GPU acceleration

The renderer is intentionally small so the individual stages of the graphics pipeline remain visible and understandable.

---

## Purpose

The main goal of TinyCarRenderer is to understand what happens between loading a 3D model and displaying pixels on the screen.

Instead of relying on a graphics engine to hide the rendering pipeline, the project manually implements the core steps involved in transforming, rasterizing, depth-testing, and lighting 3D triangles.
