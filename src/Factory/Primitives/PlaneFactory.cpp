/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PlaneFactory
*/

#include "PlaneFactory.hpp"
#include "Parser/ConfigHelper.hpp"
#include "RayTracer/Primitives/Plane.hpp"
#include <stdexcept>

std::unique_ptr<RayTracer::IPrimitive> Factory::PlaneFactory::create(
    const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const
{
    Parser::require(s, "axis",     "plane");
    Parser::require(s, "position", "plane");

    std::string axis;
    s.lookupValue("axis", axis);
    double position = Parser::getDouble(s, "position");

    Math::Point3D  planePoint(0, 0, 0);
    Math::Vector3D planeNormal(0, 0, 1);
    if (axis == "X") { planePoint = {position, 0, 0}; planeNormal = {1, 0, 0}; }
    else if (axis == "Y") { planePoint = {0, position, 0}; planeNormal = {0, 1, 0}; }
    else if (axis == "Z") { planePoint = {0, 0, position}; planeNormal = {0, 0, 1}; }
    else throw std::runtime_error("invalid axis '" + axis + "' in plane — use X, Y or Z");

    return std::make_unique<RayTracer::Plane>(planePoint, planeNormal, std::move(mat));
}
