/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerMaterialFactory
*/

#include "CheckerMaterialFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Materials/CheckerMaterial.hpp"

std::unique_ptr<RayTracer::IMaterial> Factory::CheckerMaterialFactory::create(
    const libconfig::Setting &s) const
{
    Parser::require(s, "colorEven", "checker material");
    Parser::require(s, "colorOdd",  "checker material");

    auto readColor = [&](const char *key) {
        return Math::Color(
            Parser::getInt(s[key], "r") / 255.0,
            Parser::getInt(s[key], "g") / 255.0,
            Parser::getInt(s[key], "b") / 255.0
        );
    };

    double scale = Parser::getDouble(s, "scale", 1.0);
    return std::make_unique<RayTracer::CheckerMaterial>(
        readColor("colorEven"), readColor("colorOdd"), scale
    );
}
