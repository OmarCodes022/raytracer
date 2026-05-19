# Scene Configuration

Scene files use the [libconfig++](https://hyperrealm.github.io/libconfig/) format.

---

## Renderer

Controls path tracer quality. Optional - defaults are used if omitted.

```cfg
renderer:
{
    samples  = 64;
    maxDepth = 8;
};
```

| Field | Type | Default | Description |
|---|---|---|---|
| `samples` | int | 64 | Rays per pixel - more = less noise, slower |
| `maxDepth` | int | 8 | Max ray bounces |

A low-quality preview (`preview.ppm`) is always written to disk before the full render: 1/4 resolution, 1 sample, no shadows.

---

## Camera

```cfg
camera:
{
    resolution  = { width = 1920; height = 1080; };
    position    = { x = 0; y = 0; z = 0; };
    rotation    = { x = 0.0; y = 0.0; z = 0.0; };
    fieldOfView = 72.0;
};
```

| Field | Type | Description |
|---|---|---|
| `resolution` | group | Output image size in pixels |
| `position` | group | Camera position in world space |
| `rotation` | group | Euler angles in degrees (X, Y, Z) |
| `fieldOfView` | float | Horizontal FOV in degrees |

---

## Primitives

### Sphere

```cfg
primitives:
{
    spheres = (
        {
            x = 0; y = 0; z = -1;
            r = 0.5;
            material = { type = "flat"; color = { r = 255; g = 64; b = 64; }; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `x`, `y`, `z` | float | Center position |
| `r` | float | Radius |
| `material` | group | Surface material (see Materials) |

### Plane

```cfg
primitives:
{
    planes = (
        {
            axis = "Y"; position = -0.5;
            material = { type = "flat"; color = { r = 100; g = 80; b = 60; }; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `axis` | string | `"X"`, `"Y"`, or `"Z"` |
| `position` | float | Position along the axis |
| `material` | group | Surface material |

### Cylinder

```cfg
primitives:
{
    cylinders = (
        {
            x = 0; y = -1; z = -2;
            nx = 0; ny = 1; nz = 0;
            radius = 0.7; height = 4.0;
            material = { type = "flat"; color = { r = 50; g = 150; b = 220; }; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `x`, `y`, `z` | float | Base center position |
| `nx`, `ny`, `nz` | float | Axis direction vector |
| `radius` | float | Cylinder radius |
| `height` | float | Cylinder height |
| `material` | group | Surface material |

### Cone

```cfg
primitives:
{
    cones = (
        {
            x = 0; y = -1; z = -3;
            nx = 0; ny = 1; nz = 0;
            radius = 1.5; height = 3.5;
            material = { type = "flat"; color = { r = 60; g = 180; b = 100; }; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `x`, `y`, `z` | float | Base position |
| `nx`, `ny`, `nz` | float | Axis direction vector |
| `radius` | float | Base radius |
| `height` | float | Cone height |
| `material` | group | Surface material |

### Triangle

```cfg
primitives:
{
    triangles = (
        {
            x1 = -1.0; y1 = -1.0; z1 = 0.0;
            x2 =  1.0; y2 = -1.0; z2 = 0.0;
            x3 =  0.0; y3 =  1.0; z3 = 0.0;
            material = { type = "flat"; color = { r = 100; g = 200; b = 255; }; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `x1`/`y1`/`z1` | float | First vertex |
| `x2`/`y2`/`z2` | float | Second vertex |
| `x3`/`y3`/`z3` | float | Third vertex |
| `material` | group | Surface material |

### OBJ Mesh

Loads a Wavefront OBJ file and fan-triangulates all faces. Vertices are automatically centered at the origin before any transforms are applied.

```cfg
primitives:
{
    meshes = (
        {
            file = "scenes/cat.obj";
            material = { type = "flat"; color = { r = 200; g = 160; b = 120; }; };
            rotate    = { x = 0.0; y = 90.0; z = 90.0; };
            translate = { x = -30.0; y = 0.0; z = 30.0; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `file` | string | Path to the `.obj` file |
| `material` | group | Material applied to all triangles |
| `rotate` | group | Optional rotation in degrees (applied before translate) |
| `translate` | group | Optional translation in world units |

### Scene Imports

Includes all primitives from another scene file as a subscene. Useful for reusable components (furniture, props, etc.).

```cfg
primitives:
{
    imports = (
        {
            file = "scenes/base_room.cfg";
            translate = { x = 0.0; y = 0.0; z = 0.0; };
        }
    );
};
```

| Field | Type | Description |
|---|---|---|
| `file` | string | Path to the scene file to import |
| `rotate` | group | Optional rotation applied to all imported primitives |
| `translate` | group | Optional translation applied to all imported primitives |

Imports are recursive - subscenes can themselves import other scenes.

---

## Transformations

Any primitive (and mesh/import group) supports `rotate` and `translate` blocks. Rotation is applied first (local space), then translation (world space).

```cfg
{
    x = 0; y = 0; z = -1; r = 0.5;
    material = { type = "flat"; color = { r = 255; g = 64; b = 64; }; };
    rotate    = { x = 0.0; y = 45.0; z = 0.0; };
    translate = { x = 2.0; y = 0.0; z = 0.0; };
}
```

---

## Materials

All colors use RGB values in [0, 255].

### flat

Matte surface. No reflection, no specular.

```cfg
material = { type = "flat"; color = { r = 220; g = 50; b = 50; }; };
```

| Field | Type | Description |
|---|---|---|
| `color` | group | Surface color |

### metal

Mirror surface with Phong specular highlights.

```cfg
material = {
    type = "metal";
    color     = { r = 200; g = 200; b = 200; };
    specular  = 0.9;
    shininess = 64.0;
};
```

| Field | Type | Default | Description |
|---|---|---|---|
| `color` | group | - | RGB tint of the reflection |
| `specular` | float | 0.9 | Specular highlight intensity [0, 1] |
| `shininess` | float | 64.0 | Highlight sharpness - higher = tighter spot |

### glossy

Partial reflector with Phong specular highlights.

```cfg
material = {
    type = "glossy";
    color        = { r = 220; g = 120; b = 40; };
    reflectivity = 0.4;
    specular     = 0.3;
    shininess    = 32.0;
};
```

| Field | Type | Default | Description |
|---|---|---|---|
| `color` | group | - | Surface color |
| `reflectivity` | float | 0.3 | Mirror probability per bounce [0, 1] |
| `specular` | float | 0.3 | Specular highlight intensity [0, 1] |
| `shininess` | float | 32.0 | Highlight sharpness |

### glass

Dielectric with refraction (Snell's law) and Schlick fresnel. Handles total internal reflection.

```cfg
material = { type = "glass"; ior = 1.5; };
```

| Field | Type | Default | Description |
|---|---|---|---|
| `ior` | float | 1.5 | Index of refraction (`1.33` water, `1.5` glass, `2.4` diamond) |

### checker

Procedural checkerboard from world-space X/Z coordinates.

```cfg
material = {
    type = "checker";
    colorEven = { r = 240; g = 240; b = 240; };
    colorOdd  = { r = 30;  g = 30;  b = 30;  };
    scale = 1.0;
};
```

| Field | Type | Default | Description |
|---|---|---|---|
| `colorEven` | group | - | Color for even tiles |
| `colorOdd` | group | - | Color for odd tiles |
| `scale` | float | 1.0 | Tile size in world units |

### perlin

Procedural Perlin noise texture. Blends two colors using fractional Brownian motion.

```cfg
material = {
    type = "perlin";
    color1    = { r = 30;  g = 80;  b = 160; };
    color2    = { r = 220; g = 200; b = 100; };
    frequency = 4.0;
    octaves   = 4;
};
```

| Field | Type | Default | Description |
|---|---|---|---|
| `color1` | group | - | First blend color |
| `color2` | group | - | Second blend color |
| `frequency` | float | 4.0 | Scale of the noise pattern - higher = finer detail |
| `octaves` | int | 4 | Number of noise layers - higher = more complex pattern |

---

## Lights

```cfg
lights:
{
    ambient = 0.2;
    directional = (
        { x = -1; y = -2; z = -1; intensity = 0.8; }
    );
};
```

### Ambient

A flat scalar in [0, 1]. Brightens all surfaces equally.

```cfg
ambient = 0.2;
```

### Directional

Parallel light from a fixed direction, with hard shadows.

```cfg
directional = (
    { x = -1; y = -2; z = -1; intensity = 0.9; }
);
```

| Field | Type | Default | Description |
|---|---|---|---|
| `x`, `y`, `z` | float | - | Light direction vector (not required to be normalized) |
| `intensity` | float | 1.0 | Light intensity |

---

## Full example

```cfg
renderer:
{
    samples  = 64;
    maxDepth = 8;
};

camera:
{
    resolution  = { width = 1200; height = 800; };
    position    = { x = 0; y = 1.5; z = 6; };
    rotation    = { x = -8.0; y = 0.0; z = 0.0; };
    fieldOfView = 65.0;
};

primitives:
{
    spheres = (
        { x =  0; y = 0; z = -2; r = 0.8;
          material = { type = "flat"; color = { r = 220; g = 50; b = 50; }; }; },
        { x = -2; y = 0; z = -2; r = 0.8;
          material = { type = "metal"; color = { r = 200; g = 200; b = 200; }; specular = 0.9; shininess = 64.0; }; },
        { x =  2; y = 0; z = -2; r = 0.8;
          material = { type = "perlin"; color1 = { r = 60; g = 120; b = 200; }; color2 = { r = 240; g = 220; b = 160; }; frequency = 3.0; octaves = 5; }; }
    );
    planes = (
        { axis = "Y"; position = -1;
          material = { type = "checker"; colorEven = { r = 240; g = 240; b = 240; }; colorOdd = { r = 30; g = 30; b = 30; }; scale = 1.0; }; }
    );
    imports = (
        { file = "scenes/demo_primitives.cfg"; translate = { x = 10.0; y = 0.0; z = 0.0; }; }
    );
};

lights:
{
    ambient = 0.15;
    directional = (
        { x = -1; y = -2; z = -1; intensity = 0.9; }
    );
};
```
