/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** plane
*/

#pragma once
#include "../IPrimitive.hpp"
#include <memory>

namespace RayTracer {

    class Plane : public IPrimitive {
    public:
        Math::Point3D point;
        Math::Vector3D normal;
        std::unique_ptr<IMaterial> material;

        Plane(const Math::Point3D &point, const Math::Vector3D &normal, std::unique_ptr<IMaterial> material);
        std::optional<HitRecord> hits(const Ray &ray) const override;
    };

}