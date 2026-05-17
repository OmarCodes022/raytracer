/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Translation
*/


#include "Translation.hpp"

RayTracer::Translation::Translation(std::unique_ptr<IPrimitive> primitive, const Math::Vector3D &offset)
    : _primitive(std::move(primitive)), _offset(offset)
{
}

std::optional<RayTracer::HitRecord> RayTracer::Translation::hits(const Ray &ray) const
{
    Ray localRay = ray;
    localRay.origin = ray.origin - _offset;

    auto hit = _primitive->hits(localRay);
    if (hit) {
        hit->point = hit->point + _offset;
    }
    return hit;
}

std::optional<RayTracer::AABB> RayTracer::Translation::boundingBox() const
{
    auto box = _primitive->boundingBox();
    if (!box)
        return std::nullopt;
    return AABB{box->min + _offset, box->max + _offset};
}