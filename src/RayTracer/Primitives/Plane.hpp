/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** plane
*/

#pragma once
#include "../IPrimitive.hpp"

namespace RayTracer {

    class Plane : public IPrimitive {
    public:
        Math::Point3D point;
        Math::Vector3D normal;
        Math::Color color;

        Plane(const Math::Point3D &point, const Math::Vector3D &normal, const Math::Color &color);
        std::optional<HitRecord> hits(const Ray &ray) const override;
    };

}