/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Cylinder
*/

#pragma once

#include "../IPrimitive.hpp"
#include <memory>

namespace RayTracer {

    class Cylinder : public IPrimitive {
    public:
        Math::Point3D point;
        Math::Vector3D normal;
        std::unique_ptr<IMaterial> material;
        double radius;
        double height;

        Cylinder(const Math::Point3D &point, const Math::Vector3D &normal, std::unique_ptr<IMaterial> material, double radius, double height);
        std::optional<HitRecord> hits(const Ray &ray) const override;
        std::optional<AABB>      boundingBox()        const override;
    };

}
