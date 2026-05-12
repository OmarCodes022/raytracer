/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ILight
*/

#pragma once
#include "Math.hpp"
#include "IMaterial.hpp"

namespace RayTracer {

    class ILight {
    public:
        virtual ~ILight() = default;

        virtual Math::Color computeLight(
            const Math::Point3D &hitPoint,
            const Math::Vector3D &normal,
            const IMaterial &material
        ) const = 0;
    };

}
