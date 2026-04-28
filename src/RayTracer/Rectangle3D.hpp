/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Rectangle3D
*/

#pragma once
#include "Math.hpp"

namespace RayTracer {

    class Rectangle3D {
    public:
        Math::Point3D origin;
        Math::Vector3D bottom_side;
        Math::Vector3D left_side;

        Rectangle3D() = default;
        Rectangle3D(const Math::Point3D &origin, const Math::Vector3D &bottom_side, const Math::Vector3D &left_side);
        ~Rectangle3D() = default;

        Math::Point3D pointAt(double u, double v) const;
    };

}
