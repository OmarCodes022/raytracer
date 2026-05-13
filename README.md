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

Output is written to stdout — redirect to save:

```sh
./raytracer scenes/demo.cfg > out.ppm
```

## Features

- Path tracing with multisampling and configurable max bounce depth
- **Primitives:** spheres, planes
- **Materials:** flat (matte), metal (mirror), glossy (partial reflector), glass (refraction + Schlick), checker (procedural texture)
- **Lights:** directional (with drop shadows), ambient
- **Transformations:** translation
- Scene files in [libconfig++](http://hyperrealm.github.io/libconfig/) format

## Scene format

See [`docs/scene_format.md`](docs/scene_format.md) for the full reference and [`scenes/demo.cfg`](scenes/demo.cfg) for a working example.
