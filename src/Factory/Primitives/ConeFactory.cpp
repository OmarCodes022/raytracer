/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConeFactory
*/


#include "ConeFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Primitives/Cone.hpp"

std::unique_ptr<RayTracer::IPrimitive> Factory::ConeFactory::create(
    const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const
{
    Parser::require(s, "x", "cone");
    Parser::require(s, "y", "cone");
    Parser::require(s, "z", "cone");
    Parser::require(s, "radius", "cone");
    Parser::require(s, "height", "cone");

    double x = Parser::getDouble(s, "x");
    double y = Parser::getDouble(s, "y");
    double z = Parser::getDouble(s, "z");

    double nx = Parser::getDouble(s, "nx", 0.0);
    double ny = Parser::getDouble(s, "ny", 1.0);
    double nz = Parser::getDouble(s, "nz", 0.0);

    double r = Parser::getDouble(s, "radius");
    double h = Parser::getDouble(s, "height");

    return std::make_unique<RayTracer::Cone>(Math::Point3D(x, y, z), Math::Vector3D(nx, ny, nz), std::move(mat), r, h);
}
