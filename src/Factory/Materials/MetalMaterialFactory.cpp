/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MetalMaterialFactory
*/

#include "MetalMaterialFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Materials/MetalMaterial.hpp"

std::unique_ptr<RayTracer::IMaterial> Factory::MetalMaterialFactory::create(
    const libconfig::Setting &s) const
{
    Parser::require(s, "color", "metal material");
    int r = Parser::getInt(s["color"], "r");
    int g = Parser::getInt(s["color"], "g");
    int b = Parser::getInt(s["color"], "b");
    double specular  = Parser::getDouble(s, "specular",  0.9);
    double shininess = Parser::getDouble(s, "shininess", 64.0);
    return std::make_unique<RayTracer::MetalMaterial>(
        Math::Color(r / 255.0, g / 255.0, b / 255.0), specular, shininess
    );
}
