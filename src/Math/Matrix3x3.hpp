/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Matrix3x3.hpp
*/

#pragma once
#include "Vector3D.hpp"
#include <cmath>

namespace Math {
    class Matrix3x3 {
        public:
            double m[3][3];

            Matrix3x3();
            Matrix3x3(double m00, double m01, double m02,
                    double m10, double m11, double m12,
                    double m20, double m21, double m22);
            ~Matrix3x3() = default;

            Vector3D operator*(const Vector3D &vec) const;
            Matrix3x3 operator*(const Matrix3x3 &other) const;
            Matrix3x3 transpose() const;

            static Matrix3x3 rotationX(double angleRad);
            static Matrix3x3 rotationY(double angleRad);
            static Matrix3x3 rotationZ(double angleRad);
    };
}
