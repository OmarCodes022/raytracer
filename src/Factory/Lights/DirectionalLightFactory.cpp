/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DirectionalLightFactory
*/

#include "DirectionalLightFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Lights/DirectionalLight.hpp"

std::unique_ptr<RayTracer::ILight> Factory::DirectionalLightFactory::create(
    const libconfig::Setting &s) const
{
    Parser::require(s, "x", "directional light");
    Parser::require(s, "y", "directional light");
    Parser::require(s, "z", "directional light");
    double x         = Parser::getDouble(s, "x");
    double y         = Parser::getDouble(s, "y");
    double z         = Parser::getDouble(s, "z");
    double intensity = Parser::getDouble(s, "intensity", 1.0);
    return std::make_unique<RayTracer::DirectionalLight>(Math::Vector3D(x, y, z), intensity);
}
