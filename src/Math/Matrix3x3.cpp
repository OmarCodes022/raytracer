/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Matrix3x3.cpp
*/

#include "Matrix3x3.hpp"

Math::Matrix3x3::Matrix3x3()
{
    m[0][0] = 1; m[0][1] = 0; m[0][2] = 0;
    m[1][0] = 0; m[1][1] = 1; m[1][2] = 0;
    m[2][0] = 0; m[2][1] = 0; m[2][2] = 1;
}

Math::Matrix3x3::Matrix3x3(double m00, double m01, double m02,
                    double m10, double m11, double m12,
                    double m20, double m21, double m22)
{
    m[0][0] = m00; m[0][1] = m01; m[0][2] = m02;
    m[1][0] = m10; m[1][1] = m11; m[1][2] = m12;
    m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; 
}

Math::Vector3D Math::Matrix3x3::operator*(const Vector3D &vec) const
{
    // |a b c| . |x| = | a.x + b.y + c.z|

    double resX = m[0][0] * vec.x + m[0][1] * vec.y + m[0][2] * vec.z;
    double resY = m[1][0] * vec.x + m[1][1] * vec.y + m[1][2] * vec.z; 
    double resZ = m[2][0] * vec.x + m[2][1] * vec.y + m[2][2] * vec.z; 

    return Math::Vector3D(resX, resY, resZ);
}

Math::Matrix3x3 Math::Matrix3x3::operator*(const Matrix3x3 &other) const
{
    return Math::Matrix3x3(
        m[0][0]*other.m[0][0] + m[0][1]*other.m[1][0] + m[0][2]*other.m[2][0],
        m[0][0]*other.m[0][1] + m[0][1]*other.m[1][1] + m[0][2]*other.m[2][1],
        m[0][0]*other.m[0][2] + m[0][1]*other.m[1][2] + m[0][2]*other.m[2][2],

        m[1][0]*other.m[0][0] + m[1][1]*other.m[1][0] + m[1][2]*other.m[2][0],
        m[1][0]*other.m[0][1] + m[1][1]*other.m[1][1] + m[1][2]*other.m[2][1],
        m[1][0]*other.m[0][2] + m[1][1]*other.m[1][2] + m[1][2]*other.m[2][2],

        m[2][0]*other.m[0][0] + m[2][1]*other.m[1][0] + m[2][2]*other.m[2][0],
        m[2][0]*other.m[0][1] + m[2][1]*other.m[1][1] + m[2][2]*other.m[2][1],
        m[2][0]*other.m[0][2] + m[2][1]*other.m[1][2] + m[2][2]*other.m[2][2]
    );
}

Math::Matrix3x3 Math::Matrix3x3::transpose() const
{
    return Math::Matrix3x3(
        m[0][0], m[1][0], m[2][0],
        m[0][1], m[1][1], m[2][1],
        m[0][2], m[1][2], m[2][2]
    );
}

Math::Matrix3x3 Math::Matrix3x3::rotationX(double angleRad)
{
    double c = std::cos(angleRad);
    double s = std::sin(angleRad);

    return Math::Matrix3x3(
        1, 0, 0,
        0, c, -s,
        0, s, c
    );
}

Math::Matrix3x3 Math::Matrix3x3::rotationY(double angleRad)
{
    double c = std::cos(angleRad);
    double s = std::sin(angleRad);

    return Math::Matrix3x3(
        c, 0, s,
        0, 1, 0,
        -s, 0, c
    );
}

Math::Matrix3x3 Math::Matrix3x3::rotationZ(double angleRad)
{
    double c = std::cos(angleRad);
    double s = std::sin(angleRad);

    return Math::Matrix3x3(
        c, -s, 0,
        s, c, 0,
        0, 0, 1
    );
}