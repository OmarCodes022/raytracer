/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Random
*/

#include "Random.hpp"
#include <random>
#include <cmath>

static std::mt19937 rng(std::random_device{}());

double Math::randomDouble(double min, double max)
{
    std::uniform_real_distribution<double> dist(min, max);
    return dist(rng);
}

Math::Vector3D Math::randomUnitVector()
{
    while (true) {
        Vector3D p(randomDouble(-1, 1), randomDouble(-1, 1), randomDouble(-1, 1));
        double lenSq = p.dot(p);
        if (lenSq > 1e-160 && lenSq <= 1.0)
            return p / std::sqrt(lenSq);
    }
}

Math::Vector3D Math::reflect(const Vector3D &d, const Vector3D &n)
{
    return d - n * (2.0 * d.dot(n));
}

Math::Vector3D Math::refract(const Vector3D &d, const Vector3D &n, double ratio)
{
    double cos_theta = std::min(-d.dot(n), 1.0);
    Vector3D perp  = (d + n * cos_theta) * ratio;
    Vector3D paral = n * (-std::sqrt(std::fabs(1.0 - perp.dot(perp))));
    return perp + paral;
}

bool Math::nearZero(const Vector3D &v)
{
    const double eps = 1e-8;
    return std::fabs(v.x) < eps && std::fabs(v.y) < eps && std::fabs(v.z) < eps;
}
