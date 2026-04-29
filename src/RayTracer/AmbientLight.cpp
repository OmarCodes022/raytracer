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
    const Math::Point3D &,
    const Math::Vector3D &,
    const Math::Color &color
) const
{
    return color * intensity;
}
