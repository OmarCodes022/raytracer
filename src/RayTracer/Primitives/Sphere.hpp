/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Sphere
*/

#pragma once
#include "../IPrimitive.hpp"
#include <memory>

namespace RayTracer {

    class Sphere : public IPrimitive {
    public:
        Math::Point3D center;
        double radius;
        std::unique_ptr<IMaterial> material;

        Sphere(const Math::Point3D &center, double radius, std::unique_ptr<IMaterial> material);
        std::optional<HitRecord> hits(const Ray &ray) const override;
        std::optional<AABB>      boundingBox()        const override;
    };

}
