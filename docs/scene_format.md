# Scene Configuration

Scene files use the [libconfig++](https://hyperrealm.github.io/libconfig/) format.

---

## Renderer

Controls the path tracer quality. Optional - defaults are used if omitted.

```cfg
renderer:
{
    samples  = 64;
    maxDepth = 8;
};
```

| Field | Type | Default | Description |
|---|---|---|---|
| `samples` | int | 64 | Rays fired per pixel - more = less noise, slower |
| `maxDepth` | int | 8 | Max bounces per ray - stops infinite mirror recursion |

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
| `axis` | string | `"X"`, `"Y"`, or `"Z"` - the axis the plane is perpendicular to |
| `position` | float | Position along the axis |
| `material` | group | Surface material (see Materials) |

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

| Field | Type | Default | Description |
|---|---|---|---|
| `x`, `y`, `z` | float | - | Base center position |
| `nx`, `ny`, `nz` | float | `0, 1, 0` | Axis direction vector |
| `radius` | float | - | Cylinder radius |
| `height` | float | - | Cylinder height along axis |
| `material` | group | - | Surface material (see Materials) |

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

| Field | Type | Default | Description |
|---|---|---|---|
| `x`, `y`, `z` | float | - | Apex base position |
| `nx`, `ny`, `nz` | float | `0, 1, 0` | Axis direction vector |
| `radius` | float | - | Cone base radius |
| `height` | float | - | Cone height along axis |
| `material` | group | - | Surface material (see Materials) |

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
| `x1`, `y1`, `z1` | float | First vertex position |
| `x2`, `y2`, `z2` | float | Second vertex position |
| `x3`, `y3`, `z3` | float | Third vertex position |
| `material` | group | Surface material (see Materials) |

### Translation

Any primitive can be translated by adding a `translate` block:

```cfg
{
    x = 0; y = 0; z = -1; r = 0.5;
    material = { type = "flat"; color = { r = 255; g = 64; b = 64; }; };
    translate = { x = 2; y = 0; z = 0; };
}
```

### Rotation

Any primitive can be rotated by adding a `rotate` block. Angles are in degrees, applied in X → Y → Z order.

```cfg
{
    axis = "Y"; position = 0;
    material = { type = "flat"; color = { r = 100; g = 100; b = 200; }; };
    rotate = { x = 0.0; y = 0.0; z = 30.0; };
}
```

| Field | Type | Description |
|---|---|---|
| `x` | float | Rotation around the X axis in degrees |
| `y` | float | Rotation around the Y axis in degrees |
| `z` | float | Rotation around the Z axis in degrees |

If both `rotate` and `translate` are present, rotation is applied first (local space), then translation (world space).

---

## Materials

The `type` field selects the material. All materials that take a color use RGB values in [0, 255].

### flat

Matte surface - scatters light in random directions. No reflection.

```cfg
material = { type = "flat"; color = { r = 220; g = 50; b = 50; }; };
```

| Field | Type | Description |
|---|---|---|
| `color` | group | Surface color |

### metal

Mirror surface - reflects rays in the exact mirror direction. No diffuse component.

```cfg
material = { type = "metal"; color = { r = 200; g = 200; b = 200; }; };
```

| Field | Type | Description |
|---|---|---|
| `color` | group | RGB tint of the reflection |

### glossy

Partial reflector - probabilistic blend between matte and mirror. `reflectivity=0.0` is identical to flat, `1.0` is identical to metal.

```cfg
material = { type = "glossy"; color = { r = 220; g = 120; b = 40; }; reflectivity = 0.4; };
```

| Field | Type | Default | Description |
|---|---|---|---|
| `color` | group | - | Surface color |
| `reflectivity` | float | 0.3 | Mirror probability per bounce [0, 1] |

### checker

Procedural checkerboard texture - alternates two colors based on world-space X/Z position.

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

### glass

Dielectric - refracts light using Snell's law. Reflects at grazing angles via Schlick approximation. Handles total internal reflection.

```cfg
material = { type = "glass"; ior = 1.5; };
```

| Field | Type | Default | Description |
|---|---|---|---|
| `ior` | float | 1.5 | Index of refraction - `1.33` water, `1.5` glass, `2.4` diamond |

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

| Field | Type | Description |
|---|---|---|
| `ambient` | float | Global ambient light intensity [0, 1] |
| `directional` | list | List of directional lights |

### Directional light

| Field | Type | Description |
|---|---|---|
| `x`, `y`, `z` | float | Light direction vector (does not need to be normalized) |
| `intensity` | float | Light intensity [0, 1] |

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
        { x = -2; y = 0; z = -2; r = 0.5;
          material = { type = "glass"; ior = 1.5; }; },
        { x =  2; y = 0; z = -2; r = 0.5;
          material = { type = "glossy"; color = { r = 220; g = 120; b = 40; }; reflectivity = 0.4; }; }
    );
    planes = (
        { axis = "Y"; position = -1;
          material = { type = "checker"; colorEven = { r = 240; g = 240; b = 240; }; colorOdd = { r = 30; g = 30; b = 30; }; scale = 1.0; }; }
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
