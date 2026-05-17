/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Rotation.cpp
*/

#include "Rotation.hpp"
#include <algorithm>
#include <array>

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

std::optional<RayTracer::AABB> RayTracer::Rotation::boundingBox() const
{
    auto childBox = _primitive->boundingBox();
    if (!childBox)
        return std::nullopt;

    const Math::Point3D &lo = childBox->min;
    const Math::Point3D &hi = childBox->max;

    std::array<Math::Vector3D, 8> corners = {{
        {lo.x, lo.y, lo.z}, {hi.x, lo.y, lo.z},
        {lo.x, hi.y, lo.z}, {lo.x, lo.y, hi.z},
        {hi.x, hi.y, lo.z}, {hi.x, lo.y, hi.z},
        {lo.x, hi.y, hi.z}, {hi.x, hi.y, hi.z}
    }};

    Math::Vector3D first = _rotation * corners[0];
    Math::Point3D newMin(first.x, first.y, first.z);
    Math::Point3D newMax(first.x, first.y, first.z);

    for (size_t i = 1; i < 8; i++) {
        Math::Vector3D r = _rotation * corners[i];
        newMin.x = std::min(newMin.x, r.x);
        newMin.y = std::min(newMin.y, r.y);
        newMin.z = std::min(newMin.z, r.z);
        newMax.x = std::max(newMax.x, r.x);
        newMax.y = std::max(newMax.y, r.y);
        newMax.z = std::max(newMax.z, r.z);
    }
    return AABB{newMin, newMax};
}