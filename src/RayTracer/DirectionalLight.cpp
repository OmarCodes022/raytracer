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

Math::Color RayTracer::DirectionalLight::computeLight(
    const Math::Point3D &,
    const Math::Vector3D &normal,
    const Math::Color &color
) const
{
    Math::Vector3D dir = direction.normalize();
    double diffuse = std::max(0.0, normal.dot(dir * -1.0));
    return color * (diffuse * intensity);
}
