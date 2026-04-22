/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Sphere
*/

#pragma once
#include "Math.hpp"
#include "Ray.hpp"

namespace RayTracer {

    class Sphere {
    public:
        Math::Point3D center;
        double radius;

        Sphere(const Math::Point3D &center, double radius);
        bool hits(const Ray &ray) const;
    };

}