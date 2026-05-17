/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatMaterial
*/

#include "FlatMaterial.hpp"

RayTracer::FlatMaterial::FlatMaterial(const Math::Color &color,
                                       double ambient,
                                       double diffuse)
    : _color(color)
    , _ambient(ambient)
    , _diffuse(diffuse)
{
}

Math::Color RayTracer::FlatMaterial::getColor(const Math::Point3D &) const
{
    return _color;
}

double RayTracer::FlatMaterial::getAmbient()      const { return _ambient; }
double RayTracer::FlatMaterial::getDiffuse()      const { return _diffuse; }
double RayTracer::FlatMaterial::getReflectivity() const { return 0.0; }

std::unique_ptr<RayTracer::IMaterial> RayTracer::FlatMaterial::clone() const
{
    return std::make_unique<FlatMaterial>(_color, _ambient, _diffuse);
}
