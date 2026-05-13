/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CylinderFactory
*/

#include "CylinderFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Primitives/Cylinder.hpp"

std::unique_ptr<RayTracer::IPrimitive> Factory::CylinderFactory::create(
    const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const
{
    Parser::require(s, "x", "cylinder");
    Parser::require(s, "y", "cylinder");
    Parser::require(s, "z", "cylinder");
    Parser::require(s, "radius", "cylinder");
    Parser::require(s, "height", "cylinder");

    double x = Parser::getDouble(s, "x");
    double y = Parser::getDouble(s, "y");
    double z = Parser::getDouble(s, "z");

    double nx = Parser::getDouble(s, "nx", 0.0);
    double ny = Parser::getDouble(s, "ny", 1.0);
    double nz = Parser::getDouble(s, "nz", 0.0);

    double r = Parser::getDouble(s, "radius");
    double h = Parser::getDouble(s, "height");

    return std::make_unique<RayTracer::Cylinder>(Math::Point3D(x, y, z), Math::Vector3D(nx, ny, nz), std::move(mat), r, h);
}
