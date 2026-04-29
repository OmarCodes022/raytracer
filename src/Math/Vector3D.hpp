/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Vector3D
*/

#pragma once

namespace Math {

    class Vector3D {
    public:
        double x;
        double y;
        double z;

        Vector3D() = default;
        Vector3D(double x, double y, double z);
        ~Vector3D() = default;

        double length() const;
        double dot(const Vector3D &b) const;
        Vector3D normalize() const;

        Vector3D operator+(const Vector3D &other) const;
        Vector3D &operator+=(const Vector3D &other);
        Vector3D operator-(const Vector3D &other) const;
        Vector3D &operator-=(const Vector3D &other);
        Vector3D operator*(const Vector3D &other) const;
        Vector3D &operator*=(const Vector3D &other);
        Vector3D operator/(const Vector3D &other) const;
        Vector3D &operator/=(const Vector3D &other);

        Vector3D operator*(double value) const;
        Vector3D &operator*=(double value);
        Vector3D operator/(double value) const;
        Vector3D &operator/=(double value);
    };

}
