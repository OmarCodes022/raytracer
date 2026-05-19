/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IPrimitive
*/

#pragma once
#include "Math.hpp"
#include "RayTracer/Ray.hpp"
#include "RayTracer/Materials/IMaterial.hpp"
#include "RayTracer/AABB.hpp"
#include <optional>

namespace RayTracer {

    struct HitRecord {
        double t;
        Math::Point3D point;
        Math::Vector3D normal;
        const IMaterial *material; // non-owning, primitive owns the material
    };

    class IPrimitive {
    public:
        virtual ~IPrimitive() = default;

        virtual std::optional<HitRecord> hits(const Ray &ray) const = 0;
        virtual std::optional<AABB>      boundingBox()        const { return std::nullopt; }
    };

}
