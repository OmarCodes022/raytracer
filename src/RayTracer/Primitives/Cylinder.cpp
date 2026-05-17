/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Cylinder
*/

#include "Cylinder.hpp"
#include <algorithm>
#include <cmath>

RayTracer::Cylinder::Cylinder(const Math::Point3D &point, const Math::Vector3D &normal, std::unique_ptr<IMaterial> material, double radius, double height)
    : point(point), normal(normal), material(std::move(material)), radius(radius), height(height)
{
}

std::optional<RayTracer::HitRecord> RayTracer::Cylinder::hits(const Ray &ray) const
{
    std::optional<HitRecord> closest = std::nullopt;

    auto keep = [&](std::optional<HitRecord> h) {
        if (h && (!closest || h->t < closest->t))
            closest = h;
    };

    // Test intersection with a flat disk cap
    auto checkDisk = [&](const Math::Point3D &center, const Math::Vector3D &capNormal, double r)
        -> std::optional<HitRecord>
    {
        double denom = ray.direction.dot(capNormal);
        if (std::abs(denom) < 1e-8)
            return std::nullopt;
        double t = (center - ray.origin).dot(capNormal) / denom;
        if (t < 1e-4)
            return std::nullopt;
        Math::Point3D hp = ray.origin + ray.direction * t;
        Math::Vector3D diff = hp - center;
        if (diff.dot(diff) > r * r)
            return std::nullopt;
        // Flip normal if ray hits from behind
        Math::Vector3D n = (denom > 0 ? capNormal * -1.0 : capNormal);
        return HitRecord{t, hp, n, material.get()};
    };

    Math::Vector3D distToOrigin = ray.origin - point;

    // Strip axis component to reduce to 2D circle intersection
    double rayNormal  = ray.direction.dot(normal);
    double distNormal = distToOrigin.dot(normal);
    Math::Vector3D rayProj  = ray.direction  - normal * rayNormal;
    Math::Vector3D distProj = distToOrigin   - normal * distNormal;

    // Quadratic coefficients for infinite cylinder
    double a = rayProj.dot(rayProj);
    double b = 2.0 * rayProj.dot(distProj);
    double c = distProj.dot(distProj) - (radius * radius);
    double delta = (b * b) - (4.0 * a * c);

    if (delta >= 0) {
        double sqrtDelta = std::sqrt(delta);
        double t1 = (-b - sqrtDelta) / (2.0 * a);
        double t2 = (-b + sqrtDelta) / (2.0 * a);

        for (double t : {t1, t2}) {
            if (t < 1e-4) continue;
            Math::Point3D hitPoint = ray.origin + ray.direction * t;
            double hitHeight = (hitPoint - point).dot(normal);
            // Reject hits outside the finite height range
            if (hitHeight >= 0 && hitHeight <= height) {
                Math::Point3D projectionOnAxis = point + normal * hitHeight;
                Math::Vector3D hitNormal = (hitPoint - projectionOnAxis) / radius;
                keep(HitRecord{t, hitPoint, hitNormal, material.get()});
            }
        }
    }

    keep(checkDisk(point,                   normal, radius));
    keep(checkDisk(point + normal * height, normal, radius));

    return closest;
}

std::optional<RayTracer::AABB> RayTracer::Cylinder::boundingBox() const
{
    Math::Point3D top = point + normal * height;
    double rx = radius * std::sqrt(std::max(0.0, 1.0 - normal.x * normal.x));
    double ry = radius * std::sqrt(std::max(0.0, 1.0 - normal.y * normal.y));
    double rz = radius * std::sqrt(std::max(0.0, 1.0 - normal.z * normal.z));
    return AABB{
        Math::Point3D(std::min(point.x, top.x) - rx, std::min(point.y, top.y) - ry, std::min(point.z, top.z) - rz),
        Math::Point3D(std::max(point.x, top.x) + rx, std::max(point.y, top.y) + ry, std::max(point.z, top.z) + rz)
    };
}
