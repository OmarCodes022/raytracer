/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AABB
*/

#include "AABB.hpp"
#include <algorithm>
#include <cmath>

bool RayTracer::AABB::hit(const Ray &ray, double tMin, double tMax) const
{
    auto checkAxis = [&](double origin, double dir, double boxMin, double boxMax) {
        double invD = 1.0 / dir;
        double t0 = (boxMin - origin) * invD;
        double t1 = (boxMax - origin) * invD;
        if (invD < 0.0) std::swap(t0, t1);
        tMin = std::max(tMin, t0);
        tMax = std::min(tMax, t1);
        return tMax > tMin;
    };

    return checkAxis(ray.origin.x, ray.direction.x, min.x, max.x)
        && checkAxis(ray.origin.y, ray.direction.y, min.y, max.y)
        && checkAxis(ray.origin.z, ray.direction.z, min.z, max.z);
}

RayTracer::AABB RayTracer::AABB::merge(const AABB &a, const AABB &b)
{
    return AABB{
        Math::Point3D(
            std::min(a.min.x, b.min.x),
            std::min(a.min.y, b.min.y),
            std::min(a.min.z, b.min.z)
        ),
        Math::Point3D(
            std::max(a.max.x, b.max.x),
            std::max(a.max.y, b.max.y),
            std::max(a.max.z, b.max.z)
        )
    };
}
