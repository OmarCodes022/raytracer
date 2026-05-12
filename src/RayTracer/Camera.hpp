/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#pragma once
#include "Math.hpp"
#include "Ray.hpp"
#include <cmath>
#include <numbers>

namespace RayTracer {

    class Camera {
    public:
        Math::Point3D origin;
        Math::Rectangle3D screen;
        int width;
        int height;

        double fieldOfView;
        Math::Vector3D rotation;
        double rotationX;
        double rotationY;
        double rotationZ;

        Camera();
        Camera(const Camera &other) = default;
        Camera &operator=(const Camera &other) = default;
        ~Camera() = default;

        void updateScreen();

        Ray ray(double u, double v) const;
        Ray rayForPixel(int i, int j) const;
    };
}
