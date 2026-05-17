/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Triangle
*/

#include "Triangle.hpp"
#include <algorithm>
#include <cmath>

RayTracer::Triangle::Triangle(const Math::Point3D &v0, const Math::Point3D &v1, const Math::Point3D &v2, std::unique_ptr<IMaterial> material)
    : v0(v0), v1(v1), v2(v2), material(std::move(material))
{
}

Math::Vector3D RayTracer::Triangle::cross(const Math::Vector3D &a, const Math::Vector3D &b) const
{
    double x = a.y * b.z - a.z * b.y;
    double y = a.z * b.x - a.x * b.z;
    double z = a.x * b.y - a.y * b.x;
    return Math::Vector3D(x, y, z);
}

std::optional<RayTracer::HitRecord> RayTracer::Triangle::hits(const Ray &ray) const
{
    Math::Vector3D edge1 = v1 - v0;
    Math::Vector3D edge2 = v2 - v0;

    Math::Vector3D h = cross(ray.direction, edge2);
    double a = edge1.dot(h);

    if (std::abs(a) < 1e-8)
        return std::nullopt;

    double f = 1.0 / a;
    Math::Vector3D s = ray.origin - v0;
    double u = f * s.dot(h);

    if (u < 0.0 || u > 1.0)
        return std::nullopt;

    Math::Vector3D q = cross(s, edge1);
    double v = f * ray.direction.dot(q);

    if (v < 0.0 || u + v > 1.0)
        return std::nullopt;

    double t = f * edge2.dot(q);

    if (t < 1e-4)
        return std::nullopt;

    Math::Point3D point = ray.origin + ray.direction * t;
    Math::Vector3D rawNormal = cross(edge1, edge2);
    double len = std::sqrt(rawNormal.dot(rawNormal));
    Math::Vector3D normal = (len > 0) ? rawNormal / len : rawNormal;
    // Flip normal if ray hits from behind
    if (ray.direction.dot(normal) > 0)
        normal = normal * -1.0;
    return HitRecord{t, point, normal, material.get()};
}

std::optional<RayTracer::AABB> RayTracer::Triangle::boundingBox() const
{
    constexpr double pad = 1e-4;
    return AABB{
        Math::Point3D(
            std::min({v0.x, v1.x, v2.x}) - pad,
            std::min({v0.y, v1.y, v2.y}) - pad,
            std::min({v0.z, v1.z, v2.z}) - pad
        ),
        Math::Point3D(
            std::max({v0.x, v1.x, v2.x}) + pad,
            std::max({v0.y, v1.y, v2.y}) + pad,
            std::max({v0.z, v1.z, v2.z}) + pad
        )
    };
}
