/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#pragma once

#include "Math.hpp"
#include "Ray.hpp"

namespace RayTracer {

    class Camera {

    public:
        Math::Point3D position;
        int width;
        int height;
        double fov;

        Camera() = default;
        Camera(const Math::Point3D &position, int width, int height, double fov);
        ~Camera() = default;

        Ray rayForPixel(int x, int y) const;
    };
}