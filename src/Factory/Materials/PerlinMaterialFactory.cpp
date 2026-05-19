/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PerlinMaterialFactory
*/

#include "PerlinMaterialFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Materials/PerlinMaterial.hpp"

std::unique_ptr<RayTracer::IMaterial> Factory::PerlinMaterialFactory::create(
    const libconfig::Setting &s) const
{
    Parser::require(s, "color1", "perlin material");
    Parser::require(s, "color2", "perlin material");

    auto readColor = [&](const char *key) {
        return Math::Color(
            Parser::getInt(s[key], "r") / 255.0,
            Parser::getInt(s[key], "g") / 255.0,
            Parser::getInt(s[key], "b") / 255.0
        );
    };

    double frequency = Parser::getDouble(s, "frequency", 4.0);
    int    octaves   = Parser::getInt(s, "octaves", 4);

    return std::make_unique<RayTracer::PerlinMaterial>(
        readColor("color1"), readColor("color2"), frequency, octaves
    );
}
