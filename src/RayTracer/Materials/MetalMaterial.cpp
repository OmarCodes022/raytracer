/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MetalMaterial
*/

#include "MetalMaterial.hpp"


RayTracer::MetalMaterial::MetalMaterial(const Math::Color &color, double specular, double shininess)
    : _color(color), _specular(specular), _shininess(shininess)
{
}

Math::Color RayTracer::MetalMaterial::getColor(const Math::Point3D &) const
{
    return _color;
}

double RayTracer::MetalMaterial::getAmbient()      const { return 0.0; }
double RayTracer::MetalMaterial::getDiffuse()      const { return 0.0; }
double RayTracer::MetalMaterial::getReflectivity() const { return 1.0; }

std::unique_ptr<RayTracer::IMaterial> RayTracer::MetalMaterial::clone() const
{
    return std::make_unique<MetalMaterial>(_color, _specular, _shininess);
}
