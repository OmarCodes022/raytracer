/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Triangle
*/

#pragma once
#include "../IPrimitive.hpp"
#include <memory>

namespace RayTracer {

    class Triangle : public IPrimitive {
    public:
        Math::Point3D v0;
        Math::Point3D v1;
        Math::Point3D v2;
        std::unique_ptr<IMaterial> material;

        Triangle(const Math::Point3D &v0, const Math::Point3D &v1, const Math::Point3D &v2, std::unique_ptr<IMaterial> material);
        std::optional<HitRecord> hits(const Ray &ray) const override;
        std::optional<AABB>      boundingBox()        const override;

    private:
        Math::Vector3D cross(const Math::Vector3D &a, const Math::Vector3D &b) const;
    };

}
