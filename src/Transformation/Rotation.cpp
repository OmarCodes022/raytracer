/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Rotation.cpp
*/

#include "Rotation.hpp"

RayTracer::Rotation::Rotation(std::unique_ptr<IPrimitive> primitive, double angleX, double angleY, double angleZ) : _primitive(std::move(primitive))
{
    double rx = angleX * std::numbers::pi / 180;
    double ry = angleY * std::numbers::pi / 180;
    double rz = angleZ * std::numbers::pi / 180;

    Math::Matrix3x3 Rx = Math::Matrix3x3::rotationX(rx);
    Math::Matrix3x3 Ry = Math::Matrix3x3::rotationY(ry);
    Math::Matrix3x3 Rz = Math::Matrix3x3::rotationZ(rz);

    _rotation = Rz * Ry * Rx; // (de droite à gauche)
    _inverseRotation = _rotation.transpose();
}

std::optional<RayTracer::HitRecord> RayTracer::Rotation::hits(const Ray &ray) const
{
    Ray localRay = ray;

    Math::Vector3D originAsVec(ray.origin.x, ray.origin.y, ray.origin.z);
    Math::Vector3D rotateOrigin = _inverseRotation * originAsVec;
    localRay.origin = Math::Point3D(rotateOrigin.x, rotateOrigin.y, rotateOrigin.z);

    localRay.direction = _inverseRotation * ray.direction;

    auto hit = _primitive->hits(localRay);

    if (hit) {
        Math::Vector3D pointAsVec(hit->point.x, hit->point.y, hit->point.z);
        Math::Vector3D rotatePoint = _rotation * pointAsVec;
        hit->point = Math::Point3D(rotatePoint.x, rotatePoint.y, rotatePoint.z);

        hit->normal = _rotation * hit->normal;
    }
    return hit;
}