/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlossyMaterial
*/

#include "GlossyMaterial.hpp"

RayTracer::GlossyMaterial::GlossyMaterial(
    const Math::Color &color, double reflectivity,
    double ambient, double diffuse, double specular, double shininess)
    : _color(color), _ambient(ambient), _diffuse(diffuse),
      _reflectivity(reflectivity), _specular(specular), _shininess(shininess)
{
}

Math::Color RayTracer::GlossyMaterial::getColor(const Math::Point3D &) const
{
    return _color;
}

double RayTracer::GlossyMaterial::getAmbient()      const { return _ambient; }
double RayTracer::GlossyMaterial::getDiffuse()      const { return _diffuse; }
double RayTracer::GlossyMaterial::getReflectivity() const { return _reflectivity; }

std::unique_ptr<RayTracer::IMaterial> RayTracer::GlossyMaterial::clone() const
{
    return std::make_unique<GlossyMaterial>(_color, _reflectivity, _ambient, _diffuse, _specular, _shininess);
}
