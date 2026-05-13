/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Cylinder
*/

#pragma once
#include "../IPrimitive.hpp"

namespace RayTracer {

    class Cylinder : public IPrimitive {
    public:
        Math::Point3D point;
        Math::Vector3D normal;
        double radius;
        double height;
        Math::Color color;

        Cylinder(const Math::Point3D &Point, const Math::Vector3D &Normal, double Radius, double Height, const Math::Color &Color);
        std::optional<HitRecord> hits(const Ray &ray) const override;
    };

}