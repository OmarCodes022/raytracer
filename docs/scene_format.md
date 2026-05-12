# Scene Configuration

Scene files use the [libconfig++](https://hyperrealm.github.io/libconfig/) format.

---

## Camera

```cfg
camera:
{
    resolution = { width = 1920; height = 1080; };
    position   = { x = 0; y = 0; z = 0; };
    rotation   = { x = 0.0; y = 0.0; z = 0.0; };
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
| `axis` | string | `"X"`, `"Y"`, or `"Z"` — the axis the plane is perpendicular to |
| `position` | float | Position along the axis |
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

---

## Materials

### flat

Uniform color, no texture. The default material type.

```cfg
material = { type = "flat"; color = { r = 255; g = 64; b = 64; }; };
```

| Field | Type | Description |
|---|---|---|
| `type` | string | `"flat"` |
| `color` | group | RGB values in [0, 255] |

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
camera:
{
    resolution  = { width = 800; height = 800; };
    position    = { x = 0; y = 0; z = 0; };
    rotation    = { x = 0.0; y = 0.0; z = 0.0; };
    fieldOfView = 72.0;
};

primitives:
{
    spheres = (
        {
            x = 0; y = 0; z = -1; r = 0.5;
            material = { type = "flat"; color = { r = 255; g = 64; b = 64; }; };
        }
    );
    planes = (
        {
            axis = "Y"; position = -0.5;
            material = { type = "flat"; color = { r = 100; g = 80; b = 60; }; };
        }
    );
};

lights:
{
    ambient = 0.2;
    directional = (
        { x = -1; y = -2; z = -1; intensity = 0.8; }
    );
};
```
