/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterialFactory
*/

#include "GlassMaterialFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Materials/GlassMaterial.hpp"

std::unique_ptr<RayTracer::IMaterial> Factory::GlassMaterialFactory::create(
    const libconfig::Setting &s) const
{
    double ior = Parser::getDouble(s, "ior", 1.5);
    return std::make_unique<RayTracer::GlassMaterial>(ior);
}
