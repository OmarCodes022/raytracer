/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterial
*/

#include "IMaterial.hpp"
#include "RayTracer/Primitives/IPrimitive.hpp"
#include "Math/Random.hpp"


std::optional<RayTracer::ScatterRecord> RayTracer::IMaterial::scatter(
    const Ray &in, const HitRecord &hit) const
{
    if (Math::randomDouble() < getReflectivity()) {
        Math::Vector3D r = Math::reflect(in.direction.normalize(), hit.normal);
        if (r.dot(hit.normal) <= 0)
            return std::nullopt;
        return ScatterRecord{ Ray(hit.point + hit.normal * 1e-4, r), getColor(hit.point) };
    }
    Math::Vector3D dir = hit.normal + Math::randomUnitVector();
    if (Math::nearZero(dir))
        dir = hit.normal;
    return ScatterRecord{ Ray(hit.point + hit.normal * 1e-4, dir), getColor(hit.point) };
}
