/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** bs
*/

#include "Vector3D.hpp"
#include "cmath"


Math::Vector3D::Vector3D(double x, double y, double z)
    : x(x)
    , y(y)
    , z(z)
{
}

double Math::Vector3D::length() const
{
    double res = ::pow(x, 2) + ::pow(y, 2) + ::pow(z, 2);
    return ::sqrt(res);
}

double Math::Vector3D::dot(const Vector3D &b) const
{
    int dotV = (x * b.x) + (y * b.y) + (z * b.z);
    return dotV;
}

Math::Vector3D Math::Vector3D::operator+(const Vector3D &other) const
{
    return Vector3D(x + other.x, y + other.y, z + other.z);
}

Math::Vector3D &Math::Vector3D::operator+=(const Vector3D &other)
{
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator-(const Vector3D &other) const
{
    return Vector3D(x - other.x, y - other.y, z - other.z);
}

Math::Vector3D &Math::Vector3D::operator-=(const Vector3D &other)
{
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(const Vector3D &other) const
{
    return Vector3D(x * other.x, y * other.y, z * other.z);
}

Math::Vector3D &Math::Vector3D::operator*=(const Vector3D &other)
{
    x *= other.x;
    y *= other.y;
    z *= other.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(const Vector3D &other) const
{
    return Vector3D(x / other.x, y / other.y, z / other.z);
}

Math::Vector3D &Math::Vector3D::operator/=(const Vector3D &other)
{
    x /= other.x;
    y /= other.y;
    z /= other.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(double value) const
{
    return Vector3D(x * value, y * value, z * value);
}

Math::Vector3D &Math::Vector3D::operator*=(double value)
{
    x *= value;
    y *= value;
    z *= value;
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(double value) const
{
    return Vector3D(x / value, y / value, z / value);
}

Math::Vector3D &Math::Vector3D::operator/=(double value)
{
    x /= value;
    y /= value;
    z /= value;
    return *this;
}
