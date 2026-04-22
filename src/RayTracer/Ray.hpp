/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Ray
*/

#pragma once
#include "Math.hpp"

namespace RayTracer {

    class Ray {
        public:
            Math::Point3D origin;
            Math::Vector3D direction;

            Ray() = default;
            Ray(const Math::Point3D &origin, const Math::Vector3D &direction);
            ~Ray() = default;
    };

}