/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlossyMaterialFactory
*/

#include "GlossyMaterialFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Materials/GlossyMaterial.hpp"

std::unique_ptr<RayTracer::IMaterial> Factory::GlossyMaterialFactory::create(
    const libconfig::Setting &s) const
{
    Parser::require(s, "color", "glossy material");
    int r = Parser::getInt(s["color"], "r");
    int g = Parser::getInt(s["color"], "g");
    int b = Parser::getInt(s["color"], "b");
    double reflectivity = Parser::getDouble(s, "reflectivity", 0.3);
    double specular     = Parser::getDouble(s, "specular",     0.3);
    double shininess    = Parser::getDouble(s, "shininess",    32.0);
    return std::make_unique<RayTracer::GlossyMaterial>(
        Math::Color(r / 255.0, g / 255.0, b / 255.0), reflectivity,
        1.0, 1.0, specular, shininess
    );
}
