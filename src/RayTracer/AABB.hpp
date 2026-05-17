/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AABB
*/

#pragma once
#include "Math.hpp"
#include "Ray.hpp"

namespace RayTracer {

    struct AABB {
        Math::Point3D min;
        Math::Point3D max;

        bool hit(const Ray &ray, double tMin, double tMax) const;
        static AABB merge(const AABB &a, const AABB &b);
    };

}
