/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SphereFactory
*/

#include "SphereFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Primitives/Sphere.hpp"

std::unique_ptr<RayTracer::IPrimitive> Factory::SphereFactory::create(
    const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const
{
    Parser::require(s, "x", "sphere");
    Parser::require(s, "y", "sphere");
    Parser::require(s, "z", "sphere");
    Parser::require(s, "r", "sphere");
    double x = Parser::getDouble(s, "x");
    double y = Parser::getDouble(s, "y");
    double z = Parser::getDouble(s, "z");
    double r = Parser::getDouble(s, "r");
    return std::make_unique<RayTracer::Sphere>(Math::Point3D(x, y, z), r, std::move(mat));
}
