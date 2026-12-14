<div align="center">

# ✨ Raytracer

**A physically based path tracer in modern C++: glass, metal, procedural textures and OBJ meshes, rendered from plain-text scene files.**

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)
![Build](https://img.shields.io/badge/build-make-427819)
![From scratch](https://img.shields.io/badge/renderer-from_scratch-ff6b35)
![Output](https://img.shields.io/badge/output-PPM-6b7280)

![Materials showcase](docs/renders/demo_materials.png)

</div>

## Gallery

| | |
|---|---|
| ![Refraction](docs/renders/showcase_refraction.png) | ![Reflections](docs/renders/showcase_reflections.png) |
| **Glass**: refraction with Schlick's Fresnel approximation | **Metal**: mirror reflections with Phong highlights |
| ![OBJ mesh](docs/renders/demo_cat.png) | ![Textures](docs/renders/showcase_textures.png) |
| **Meshes**: any OBJ model, here a cat | **Procedural textures**: checker and Perlin noise |
| ![High quality mesh](docs/renders/showcase_mesh_hq.png) | ![Primitives](docs/renders/demo_primitives.png) |
| High-sample mesh render | Every primitive type |

## Features

- **Path tracing** with multisampling and a configurable maximum bounce depth.
- **Primitives**: spheres, planes, cylinders, cones, triangles and OBJ meshes.
- **Materials**: matte, metal (mirror + specular), glossy (partial reflector), glass (refraction + Schlick), checker and Perlin noise.
- **Phong specular highlights** on metal and glossy surfaces.
- **Lights**: directional with hard shadows, and ambient.
- **Transformations**: rotate and translate any primitive or mesh group.
- **Composable scenes**: a scene file can import other scene files as reusable sub-scenes.
- **Instant preview**: a quarter-resolution, shadow-free `preview.ppm` is written before the full render starts.
- Object-oriented design with interfaces for primitives, materials and lights, so new ones plug in without touching the renderer.

## Quickstart

Requires a C++ compiler, `make` and [libconfig++](http://hyperrealm.github.io/libconfig/) (`brew install libconfig` on macOS, `apt install libconfig++-dev` on Debian/Ubuntu).

```sh
make
./raytracer scenes/demo_materials.cfg > out.ppm
./raytracer --help
```

The image is written to stdout in PPM format, so redirect it to a file.

## Scene files

Scenes are plain-text [libconfig](http://hyperrealm.github.io/libconfig/) files: a camera, a list of primitives with their materials, and lights. Full reference: [`docs/scene_format.md`](docs/scene_format.md).

Ready-to-render examples live in [`scenes/`](scenes/):

| File | Shows |
|---|---|
| `demo_primitives.cfg` | All primitive types |
| `demo_materials.cfg` | All materials side by side |
| `demo_cat.cfg` | OBJ mesh render |
| `demo_rotation.cfg` | Rotation and translation |
| `showcase_*.cfg` | One scene per feature: refraction, reflections, shadows, textures, imports and more |

## Team

Built by [Omar Ahmed](https://github.com/OmarCodes022) with Marianne and Aurélien Poirot.
