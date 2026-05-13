/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Cone
*/

#include "Cone.hpp"
#include <cmath>

RayTracer::Cone::Cone(const Math::Point3D &point, const Math::Vector3D &normal, std::unique_ptr<IMaterial> material, double radius, double height)
        : point(point), normal(normal), material(std::move(material)), radius(radius), height(height)
{
}

std::optional<RayTracer::HitRecord> RayTracer::Cone::hits(const Ray &ray) const
{
    Math::Vector3D distToOrigin = ray.origin - point;

    double slope = radius / height;
    double slopeSq = slope * slope;
    double RayNormal = ray.direction.dot(normal);
    double distnormal = distToOrigin.dot(normal);


    Math::Vector3D rayProj = ray.direction - normal * RayNormal;
    Math::Vector3D distProj = distToOrigin - normal * distnormal;


    double a = rayProj.dot(rayProj) - slopeSq * (RayNormal * RayNormal);
    double b = 2.0 * (rayProj.dot(distProj) - slopeSq * (RayNormal * distnormal));
    double c = distProj.dot(distProj) - slopeSq * (distnormal * distnormal);
    double delta = (b * b) - (4.0 * a * c);

    if (delta < 0) {
        return std::nullopt;
    }

    double sqrtDelta = std::sqrt(delta);
    double t1 = (-b - sqrtDelta) / (2.0 * a);
    double t2 = (-b + sqrtDelta) / (2.0 * a);

    for (double t : {t1, t2}) {
        if (t < 1e-4)
            continue;

        Math::Point3D hitPoint = ray.origin + ray.direction * t;
        double hitHeight = (hitPoint - point).dot(normal);

        if (hitHeight >= 0 && hitHeight <= height) {
            Math::Vector3D radialVec = hitPoint - (point + normal * hitHeight);
            double r = std::sqrt(radialVec.dot(radialVec));
            Math::Vector3D unitRadial = (r > 1e-6) ? (radialVec / r) : radialVec;
            Math::Vector3D normalDir = unitRadial - normal * slope;
            double n = std::sqrt(normalDir.dot(normalDir));
            Math::Vector3D final = normalDir / n;
            return HitRecord{t, hitPoint, final, material.get()};
        }
    }
    return std::nullopt;
}