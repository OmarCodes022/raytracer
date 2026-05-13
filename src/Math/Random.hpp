/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Random
*/

#pragma once
#include "Vector3D.hpp"

namespace Math {

    double   randomDouble(double min = 0.0, double max = 1.0);
    Vector3D randomUnitVector();
    Vector3D reflect(const Vector3D &d, const Vector3D &n);
    Vector3D refract(const Vector3D &d, const Vector3D &n, double ratio);
    bool     nearZero(const Vector3D &v);

}
