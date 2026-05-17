/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DirectionalLight
*/

#pragma once
#include "../ILight.hpp"

namespace RayTracer {

    class DirectionalLight : public ILight {
    public:
        Math::Vector3D direction;
        double intensity;

        DirectionalLight(const Math::Vector3D &direction, double intensity);

        Math::Color computeLight(
            const Math::Point3D  &hitPoint,
            const Math::Vector3D &normal,
            const IMaterial      &material,
            const Math::Vector3D &viewDir
        ) const override;

        bool           castsShadow()                            const override;
        Math::Vector3D shadowDirection(const Math::Point3D &p)  const override;
    };

}
