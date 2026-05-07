/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Plane
*/

#include "Plane.hpp"
#include <cmath>


#include "Plane.hpp"
#include <cmath>


RayTracer::Plane::Plane(const Math::Point3D &point, const Math::Vector3D &normal, const Math::Color &color)
        : point(point), normal(normal), color(color)
{
}

std::optional<RayTracer::HitRecord> RayTracer::Plane::hits(const Ray &ray) const
{
    double denom = ray.direction.dot(normal);

    if (std::abs(denom) < 1e-6) {
        return std::nullopt;
    }
    double t = (point - ray.origin).dot(normal) / denom;

    if (t < 1e-4) {
        return std::nullopt;
    }

    Math::Point3D hitPoint = ray.origin + (ray.direction * t);
    Math::Vector3D outwardNormal = (denom > 0) ? (normal * -1.0) : normal;
    Math::Vector3D finalNormal = outwardNormal.normalize();

    return HitRecord{t, hitPoint, finalNormal, color};
}