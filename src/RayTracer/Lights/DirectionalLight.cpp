/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DirectionalLight
*/

#include "DirectionalLight.hpp"
#include "../../Math/Random.hpp"
#include <algorithm>
#include <cmath>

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
    const Math::Point3D  &point,
    const Math::Vector3D &normal,
    const IMaterial      &material,
    const Math::Vector3D &viewDir
) const
{
    Math::Vector3D dir = direction.normalize();
    double diff = std::max(0.0, normal.dot(dir * -1.0));
    Math::Color result = material.getColor(point) * (diff * intensity * material.getDiffuse());

    if (material.getSpecular() > 0.0) {
        Math::Vector3D R = Math::reflect(dir, normal);
        double spec = std::pow(std::max(0.0, R.dot(viewDir)), material.getShininess());
        result = result + Math::Color(1, 1, 1) * (spec * intensity * material.getSpecular());
    }
    return result;
}
