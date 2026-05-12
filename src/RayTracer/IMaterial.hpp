/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterial
*/

#pragma once
#include "Math.hpp"

namespace RayTracer {

    class IMaterial {
    public:
        virtual ~IMaterial() = default;

        // takes point for future texture/UV support
        virtual Math::Color getColor(const Math::Point3D &point) const = 0;
        virtual double getAmbient()   const = 0;
        virtual double getDiffuse()   const = 0;
        virtual double getSpecular()  const = 0;
        virtual double getShininess() const = 0;
    };

}
