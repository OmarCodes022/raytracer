/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#pragma once
#include "Math.hpp"
#include "Ray.hpp"
#include "Rectangle3D.hpp"

namespace RayTracer {

    class Camera {
    public:
        Math::Point3D origin;
        Rectangle3D screen;

        Camera();
        Camera(const Camera &other) = default;
        Camera &operator=(const Camera &other) = default;
        ~Camera() = default;

        Ray ray(double u, double v) const;
    };

}
