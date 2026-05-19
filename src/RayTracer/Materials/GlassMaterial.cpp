/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterial
*/

#include "GlassMaterial.hpp"
#include "RayTracer/Primitives/IPrimitive.hpp"
#include "../../Math/Random.hpp"
#include <cmath>

RayTracer::GlassMaterial::GlassMaterial(double ior) : _ior(ior) {}

Math::Color RayTracer::GlassMaterial::getColor(const Math::Point3D &) const
{
    return Math::Color(1, 1, 1);
}

std::optional<RayTracer::ScatterRecord> RayTracer::GlassMaterial::scatter(
    const Ray &in, const HitRecord &hit) const
{
    Math::Vector3D unitDir = in.direction.normalize();
    bool entering = unitDir.dot(hit.normal) < 0;
    double ri = entering ? (1.0 / _ior) : _ior;
    Math::Vector3D n = entering ? hit.normal : hit.normal * -1.0;

    double cos_theta = std::min(-unitDir.dot(n), 1.0);
    double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

    double r0 = (1.0 - ri) / (1.0 + ri);
    r0 = r0 * r0;
    double schlick = r0 + (1.0 - r0) * std::pow(1.0 - cos_theta, 5);

    Math::Vector3D dir;
    if (ri * sin_theta > 1.0 || schlick > Math::randomDouble())
        dir = Math::reflect(unitDir, n);
    else
        dir = Math::refract(unitDir, n, ri);

    double sign = dir.dot(hit.normal) > 0 ? 1.0 : -1.0;
    Math::Point3D origin = hit.point + hit.normal * (sign * 1e-4);
    return ScatterRecord{ Ray(origin, dir), Math::Color(1, 1, 1) };
}

std::unique_ptr<RayTracer::IMaterial> RayTracer::GlassMaterial::clone() const
{
    return std::make_unique<GlassMaterial>(_ior);
}
