/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AmbientLight
*/

#include "AmbientLight.hpp"

RayTracer::AmbientLight::AmbientLight(double intensity)
    : intensity(intensity)
{
}

Math::Color RayTracer::AmbientLight::computeLight(
    const Math::Point3D  &point,
    const Math::Vector3D &,
    const IMaterial      &material,
    const Math::Vector3D &
) const
{
    return material.getColor(point) * (intensity * material.getAmbient());
}
