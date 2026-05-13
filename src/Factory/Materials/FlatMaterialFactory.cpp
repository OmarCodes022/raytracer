/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatMaterialFactory
*/

#include "FlatMaterialFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Materials/FlatMaterial.hpp"

std::unique_ptr<RayTracer::IMaterial> Factory::FlatMaterialFactory::create(
    const libconfig::Setting &s) const
{
    Parser::require(s, "color", "flat material");
    int r = Parser::getInt(s["color"], "r");
    int g = Parser::getInt(s["color"], "g");
    int b = Parser::getInt(s["color"], "b");
    return std::make_unique<RayTracer::FlatMaterial>(
        Math::Color(r / 255.0, g / 255.0, b / 255.0)
    );
}
