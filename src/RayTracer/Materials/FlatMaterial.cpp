/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatMaterial
*/

#include "FlatMaterial.hpp"

RayTracer::FlatMaterial::FlatMaterial(const Math::Color &color,
                                       double ambient,
                                       double diffuse,
                                       double specular,
                                       double shininess)
    : _color(color)
    , _ambient(ambient)
    , _diffuse(diffuse)
    , _specular(specular)
    , _shininess(shininess)
{
}

Math::Color RayTracer::FlatMaterial::getColor(const Math::Point3D &) const
{
    return _color;
}

double RayTracer::FlatMaterial::getAmbient()   const { return _ambient; }
double RayTracer::FlatMaterial::getDiffuse()   const { return _diffuse; }
double RayTracer::FlatMaterial::getSpecular()  const { return _specular; }
double RayTracer::FlatMaterial::getShininess() const { return _shininess; }
