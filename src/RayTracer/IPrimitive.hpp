/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IPrimitive
*/

#pragma once
#include "Math.hpp"
#include "Ray.hpp"
#include <optional>

namespace RayTracer {

    struct HitRecord {
        double t;
        Math::Point3D point;
        Math::Vector3D normal;
        Math::Color color;
    };

    class IPrimitive {
    public:
        virtual ~IPrimitive() = default;

        virtual std::optional<HitRecord> hits(const Ray &ray) const = 0;
    };

}
