/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Point
*/

#pragma once
#include "Vector3D.hpp"

namespace Math {

    class Point3D {
    public:
        double x;
        double y;
        double z;

        Point3D() = default;
        Point3D(double x, double y, double z);
        ~Point3D() = default;

        Point3D operator+(const Vector3D &v) const;
        Point3D operator-(const Vector3D &v) const;
        Vector3D operator+(const Point3D &p) const;
        Vector3D operator-(const Point3D &p) const;
    };

}
