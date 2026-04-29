# Raytracer

A ray tracing engine that renders 3D scenes to PPM format.

## Build

```sh
make
```

## Usage

```sh
./raytracer <scene_file>
./raytracer --help
```

## Scene file

See `scenes/demo.cfg` for a full example. Format uses [libconfig++](http://hyperrealm.github.io/libconfig/).

```
camera:
{
    resolution = { width = 800; height = 800; };
    position = { x = 0; y = 0; z = 0; };
};

primitives:
{
    spheres = (
        { x = 0; y = 0; z = -1; r = 0.5; color = { r = 255; g = 64; b = 64; }; }
    );
};

lights:
{
    ambient = 0.2;
    directional = (
        { x = -1; y = -1; z = -1; intensity = 0.8; }
    );
};
```

## Output

Writes PPM to stdout — redirect to a file to save:

```sh
./raytracer scenes/demo.cfg > out.ppm
```
