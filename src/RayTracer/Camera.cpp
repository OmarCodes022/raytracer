/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#include "Camera.hpp"

Camera::Camera(const Math::Point3D &position, int width, int height, double fov)
    : position(position)
    , width(width)
    , height(height)
    , fov(fov)
{
}

Ray rayForPixel(int x, int y) const
{
    double screenX = (2.0 * (x + 0.5) / width - 1.0);
    double screenY = 1.0 - 2.0 * (y + 0.5) / height;

    Math::Vector3D direction(screenX, screenY, 1.0);
    RayTracer::Ray ray(position, direction);    
}
