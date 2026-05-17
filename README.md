# Raytracer

A path tracing engine that renders 3D scenes to PPM format.

## Build

```sh
make
```

## Usage

```sh
./raytracer <scene_file>
./raytracer --help
```

Output is written to stdout - redirect to save:

```sh
./raytracer scenes/demo_materials.cfg > out.ppm
```

A low-quality `preview.ppm` is written to disk automatically before the full render starts.

## Features

- Path tracing with multisampling and configurable max bounce depth
- **Primitives:** spheres, planes, cylinders, cones, triangles, OBJ mesh files
- **Materials:** flat (matte), metal (mirror + specular), glossy (partial reflector + specular), glass (refraction + Schlick), checker (procedural checkerboard), perlin (procedural noise)
- **Phong specular highlights** on metal and glossy materials
- **Lights:** directional (hard shadows), ambient
- **Transformations:** rotation and translation on any primitive or mesh group
- **Scene imports:** a scene file can include other scene files as reusable subscenes
- **Preview renderer:** automatic 1/4-resolution shadow-free preview written to `preview.ppm`
- Scene files in [libconfig++](http://hyperrealm.github.io/libconfig/) format

## Scene format

See [`docs/scene_format.md`](docs/scene_format.md) for the full reference.

## Demo scenes

| File | Description |
|---|---|
| `scenes/demo_primitives.cfg` | All primitive types |
| `scenes/demo_materials.cfg` | All material types side by side |
| `scenes/demo_cat.cfg` | OBJ mesh render (cat model) |
| `scenes/demo_rotation.cfg` | Rotation and translation examples |
