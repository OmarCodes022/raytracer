/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Rotation.hpp
*/

#pragma once
#include <memory>
#include <cmath>
#include <numbers>
#include "../RayTracer/Primitives/IPrimitive.hpp"

namespace RayTracer {
    class Rotation : public IPrimitive {
        private:
            std::unique_ptr<IPrimitive> _primitive;
            Math::Matrix3x3 _rotation;
            Math::Matrix3x3 _inverseRotation;
        public:
            Rotation(std::unique_ptr<IPrimitive> primitive, double angleX, double angleY, double angleZ);
            std::optional<HitRecord> hits(const Ray &ray) const override;
            std::optional<AABB>      boundingBox()        const override;
    };
}