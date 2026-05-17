/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** AmbientLight
*/

#pragma once
#include "../ILight.hpp"

namespace RayTracer {

    class AmbientLight : public ILight {
    public:
        double intensity;

        AmbientLight(double intensity);

        Math::Color computeLight(
            const Math::Point3D  &hitPoint,
            const Math::Vector3D &normal,
            const IMaterial      &material,
            const Math::Vector3D &viewDir
        ) const override;

        bool castsShadow() const override { return false; }
    };

}
