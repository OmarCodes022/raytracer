/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ILight
*/

#pragma once
#include "Math.hpp"
#include "RayTracer/Materials/IMaterial.hpp"

namespace RayTracer {

    class ILight {
    public:
        virtual ~ILight() = default;

        virtual Math::Color computeLight(
            const Math::Point3D  &hitPoint,
            const Math::Vector3D &normal,
            const IMaterial      &material,
            const Math::Vector3D &viewDir
        ) const = 0;

        virtual bool           castsShadow()                           const { return false; }
        virtual Math::Vector3D shadowDirection(const Math::Point3D &)  const { return {};    }
    };

}
