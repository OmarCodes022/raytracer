/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Vector3D
*/

#include "Vector3D.hpp"
#include <cmath>

Math::Vector3D::Vector3D(double x, double y, double z)
    : x(x), y(y), z(z)
{
}

double Math::Vector3D::length() const
{
    return std::sqrt(x*x + y*y + z*z);
}

Math::Vector3D Math::Vector3D::normalize() const
{
    return *this / length();
}

double Math::Vector3D::dot(const Vector3D &b) const
{
    return x * b.x + y * b.y + z * b.z;
}

Math::Vector3D Math::Vector3D::operator+(const Vector3D &o) const { return {x+o.x, y+o.y, z+o.z}; }
Math::Vector3D &Math::Vector3D::operator+=(const Vector3D &o) { x+=o.x; y+=o.y; z+=o.z; return *this; }
Math::Vector3D Math::Vector3D::operator-(const Vector3D &o) const { return {x-o.x, y-o.y, z-o.z}; }
Math::Vector3D &Math::Vector3D::operator-=(const Vector3D &o) { x-=o.x; y-=o.y; z-=o.z; return *this; }
Math::Vector3D Math::Vector3D::operator*(const Vector3D &o) const { return {x*o.x, y*o.y, z*o.z}; }
Math::Vector3D &Math::Vector3D::operator*=(const Vector3D &o) { x*=o.x; y*=o.y; z*=o.z; return *this; }
Math::Vector3D Math::Vector3D::operator/(const Vector3D &o) const { return {x/o.x, y/o.y, z/o.z}; }
Math::Vector3D &Math::Vector3D::operator/=(const Vector3D &o) { x/=o.x; y/=o.y; z/=o.z; return *this; }

Math::Vector3D Math::Vector3D::operator*(double v) const { return {x*v, y*v, z*v}; }
Math::Vector3D &Math::Vector3D::operator*=(double v) { x*=v; y*=v; z*=v; return *this; }
Math::Vector3D Math::Vector3D::operator/(double v) const { return {x/v, y/v, z/v}; }
Math::Vector3D &Math::Vector3D::operator/=(double v) { x/=v; y/=v; z/=v; return *this; }
