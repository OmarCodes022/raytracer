/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DirectionalLight
*/

#include "DirectionalLight.hpp"
#include <algorithm>

RayTracer::DirectionalLight::DirectionalLight(const Math::Vector3D &direction, double intensity)
    : direction(direction), intensity(intensity)
{
}

bool RayTracer::DirectionalLight::castsShadow() const
{
    return true;
}

Math::Vector3D RayTracer::DirectionalLight::shadowDirection(const Math::Point3D &) const
{
    return direction.normalize() * -1.0;
}

Math::Color RayTracer::DirectionalLight::computeLight(
    const Math::Point3D &point,
    const Math::Vector3D &normal,
    const IMaterial &material
) const
{
    Math::Vector3D dir = direction.normalize();
    double diff = std::max(0.0, normal.dot(dir * -1.0));
    return material.getColor(point) * (diff * intensity * material.getDiffuse());
}
