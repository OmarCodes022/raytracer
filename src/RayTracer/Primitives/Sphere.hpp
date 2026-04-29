/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Sphere
*/

#pragma once
#include "../IPrimitive.hpp"

namespace RayTracer {

    class Sphere : public IPrimitive {
    public:
        Math::Point3D center;
        double radius;
        Math::Color color;

        Sphere(const Math::Point3D &center, double radius, const Math::Color &color);
        std::optional<HitRecord> hits(const Ray &ray) const override;
    };

}
