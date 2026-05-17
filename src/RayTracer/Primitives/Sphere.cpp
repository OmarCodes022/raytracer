/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Sphere
*/

#include "Sphere.hpp"
#include <cmath>

RayTracer::Sphere::Sphere(const Math::Point3D &center, double radius, std::unique_ptr<IMaterial> material)
    : center(center), radius(radius), material(std::move(material))
{
}

std::optional<RayTracer::HitRecord> RayTracer::Sphere::hits(const Ray &ray) const
{
    Math::Vector3D oc = ray.origin - center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - radius * radius;
    double delta = b * b - 4 * a * c;

    if (delta < 0)
        return std::nullopt;

    double t = (-b - std::sqrt(delta)) / (2.0 * a);
    if (t < 1e-4)
        t = (-b + std::sqrt(delta)) / (2.0 * a);
    if (t < 1e-4)
        return std::nullopt;

    Math::Point3D point = ray.origin + ray.direction * t;
    Math::Vector3D normal = (point - center) / radius;

    return HitRecord{t, point, normal, material.get()};
}

std::optional<RayTracer::AABB> RayTracer::Sphere::boundingBox() const
{
    Math::Vector3D r(radius, radius, radius);
    return AABB{center - r, center + r};
}
