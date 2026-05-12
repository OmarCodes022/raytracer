/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#include "Camera.hpp"

RayTracer::Camera::Camera()
    : origin(0, 0, 0)
    , screen(Math::Point3D(-1, -1, -1), Math::Vector3D(2, 0, 0), Math::Vector3D(0, 2, 0))
    , width(400)
    , height(400)
    , fieldOfView(72.0)
{
    updateScreen();
}

void RayTracer::Camera::updateScreen()
{
    double h = tan(fieldOfView / 2 * std::numbers::pi / 180);
    double half_height = h * static_cast<double>(height) / width;

    screen = Math::Rectangle3D(
        Math::Point3D(-h, -half_height, -1),
        Math::Vector3D(2 * h, 0, 0),
        Math::Vector3D(0, 2 * half_height, 0)
    );

}

RayTracer::Ray RayTracer::Camera::rayForPixel(int i, int j) const
{
    double u = double(i) / (width - 1);
    double v = double(j) / (height - 1);
    return ray(u, v);
}

RayTracer::Ray RayTracer::Camera::ray(double u, double v) const
{
    Math::Point3D target = screen.pointAt(u, v);
    Math::Vector3D direction = target - origin;
    
    return Ray(origin, direction);
}
