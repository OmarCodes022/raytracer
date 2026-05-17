/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleFactory
*/

#include "TriangleFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Primitives/Triangle.hpp"


std::unique_ptr<RayTracer::IPrimitive> Factory::TriangleFactory::create(const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const
{
    Parser::require(s, "x1", "triangle");
    Parser::require(s, "y1", "triangle");
    Parser::require(s, "z1", "triangle");

    Parser::require(s, "x2", "triangle");
    Parser::require(s, "y2", "triangle");
    Parser::require(s, "z2", "triangle");

    Parser::require(s, "x3", "triangle");
    Parser::require(s, "y3", "triangle");
    Parser::require(s, "z3", "triangle");

    double x1 = Parser::getDouble(s, "x1");
    double y1 = Parser::getDouble(s, "y1");
    double z1 = Parser::getDouble(s, "z1");

    double x2 = Parser::getDouble(s, "x2");
    double y2 = Parser::getDouble(s, "y2");
    double z2 = Parser::getDouble(s, "z2");

    double x3 = Parser::getDouble(s, "x3");
    double y3 = Parser::getDouble(s, "y3");
    double z3 = Parser::getDouble(s, "z3");

    return std::make_unique<RayTracer::Triangle>(Math::Point3D(x1, y1, z1), Math::Point3D(x2, y2, z2), Math::Point3D(x3, y3, z3), std::move(mat));
}
