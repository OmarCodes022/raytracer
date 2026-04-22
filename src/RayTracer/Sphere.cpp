/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Sphere
*/

#include "Sphere.hpp"


RayTracer::Sphere::Sphere(const Math::Point3D &center, double radius)
    : center(center), radius(radius)
{
}

// Quadratic formula (https://en.wikipedia.org/wiki/Quadratic_equation)
bool RayTracer::Sphere::hits(const Ray &ray) const
{
    Math::Vector3D oc = ray.origin - center;

    double a = ray.direction.dot(ray.direction);
    double b = 2.0 * oc.dot(ray.direction);
    double c = oc.dot(oc) - radius * radius;

    double delta = b * b - 4 * a * c;

    return delta >= 0;
}