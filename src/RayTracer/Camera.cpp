/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Camera
*/

#include "Camera.hpp"

static Math::Vector3D rotateAroundX(const Math::Vector3D &v, double angleRad)
{
    double new_x = v.x;
    double new_y = v.y * std::cos(angleRad) - v.z * std::sin(angleRad);
    double new_z = v.y * std::sin(angleRad) + v.z * std::cos(angleRad);

    return Math::Vector3D(new_x, new_y, new_z);
}

static Math::Vector3D rotateAroundY(const Math::Vector3D &v, double angleRad)
{
    double new_x = v.x * std::cos(angleRad) + v.z * std::sin(angleRad);
    double new_y = v.y;
    double new_z = -(v.x) * std::sin(angleRad) + v.z * std::cos(angleRad);

    return Math::Vector3D(new_x, new_y, new_z);

}

static Math::Vector3D rotateAroundZ(const Math::Vector3D &v, double angleRad)
{
    double new_x = v.x * std::cos(angleRad) - v.y * std::sin(angleRad);
    double new_y = v.x * std::sin(angleRad) + v.y * std::cos(angleRad);
    double new_z = v.z;

    return Math::Vector3D(new_x, new_y, new_z);

}

RayTracer::Camera::Camera()
    : origin(0, 0, 0)
    , screen(Math::Point3D(-1, -1, -1), Math::Vector3D(2, 0, 0), Math::Vector3D(0, 2, 0))
    , width(400)
    , height(400)
    , fieldOfView(72.0)
    , rotation(0, 0, 0)
{
    updateScreen();
}

void RayTracer::Camera::updateScreen()
{
    double rx = rotation.x * std::numbers::pi / 180;
    double ry = rotation.y * std::numbers::pi / 180;
    double rz = rotation.z * std::numbers::pi / 180;

    Math::Vector3D forward(0, 0, -1);
    Math::Vector3D right(1, 0, 0);
    Math::Vector3D up(0, 1, 0);
   
    forward = rotateAroundX(forward, rx);
    right = rotateAroundX(right, rx);
    up = rotateAroundX(up, rx);

    forward = rotateAroundY(forward, ry);
    right = rotateAroundY(right, ry);
    up = rotateAroundY(up, ry);

    forward = rotateAroundZ(forward, rz);
    right = rotateAroundZ(right, rz);
    up = rotateAroundZ(up, rz);

    double h = tan(fieldOfView / 2 * std::numbers::pi / 180);
    double half_height = h * static_cast<double>(height) / width;

    Math::Point3D corner = origin + forward - right * h - up * half_height;

    screen = Math::Rectangle3D(
        corner,
        right * (2 * h),
        up * (2 * half_height)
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
