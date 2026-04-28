/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Rectangle3D
*/

#include "Rectangle3D.hpp"

RayTracer::Rectangle3D::Rectangle3D(const Math::Point3D &origin, const Math::Vector3D &bottom_side, const Math::Vector3D &left_side)
    : origin(origin), bottom_side(bottom_side), left_side(left_side)
{
}

Math::Point3D RayTracer::Rectangle3D::pointAt(double u, double v) const
{
    return origin + bottom_side * u + left_side * v;
}
