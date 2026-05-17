/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerMaterial
*/

#include "CheckerMaterial.hpp"
#include <cmath>

RayTracer::CheckerMaterial::CheckerMaterial(
    const Math::Color &even, const Math::Color &odd, double scale)
    : _even(even), _odd(odd), _scale(scale)
{
}

Math::Color RayTracer::CheckerMaterial::getColor(const Math::Point3D &point) const
{
    int ix = static_cast<int>(std::floor(point.x / _scale));
    int iz = static_cast<int>(std::floor(point.z / _scale));
    return ((ix + iz) % 2 == 0) ? _even : _odd;
}

std::unique_ptr<RayTracer::IMaterial> RayTracer::CheckerMaterial::clone() const
{
    return std::make_unique<CheckerMaterial>(_even, _odd, _scale);
}
