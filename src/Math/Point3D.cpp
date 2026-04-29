/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Point
*/

#include "Point3D.hpp"

Math::Point3D::Point3D(double x, double y, double z)
    : x(x), y(y), z(z)
{
}

Math::Point3D Math::Point3D::operator+(const Vector3D &v) const
{
    return Point3D(x + v.x, y + v.y, z + v.z);
}

Math::Point3D Math::Point3D::operator-(const Vector3D &v) const
{
    return Point3D(x - v.x, y - v.y, z - v.z);
}

Math::Vector3D Math::Point3D::operator+(const Point3D &p) const
{
    return Vector3D(x + p.x, y + p.y, z + p.z);
}

Math::Vector3D Math::Point3D::operator-(const Point3D &p) const
{
    return Vector3D(x - p.x, y - p.y, z - p.z);
}
