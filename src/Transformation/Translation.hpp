/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Translation.hpp
*/

#pragma once
#include <memory>
#include "../RayTracer/Primitives/IPrimitive.hpp"

namespace RayTracer {
    class Translation : public IPrimitive {
    public:
        Translation(std::unique_ptr<IPrimitive> primitive, const Math::Vector3D &offset);
        std::optional<HitRecord> hits(const Ray &ray) const override;
        std::optional<AABB>      boundingBox()        const override;

    private:
        std::unique_ptr<IPrimitive> _primitive;
        Math::Vector3D _offset;
    };
}