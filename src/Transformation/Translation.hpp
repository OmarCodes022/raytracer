/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Translation.hpp
*/

#pragma once
#include <memory>
#include "../IPrimitive.hpp"

namespace RayTracer {
    class Translation : public IPrimitive {
    public:
        Translation(std::shared_ptr<IPrimitive> primitive, const Math::Vector3D &offset);
        std::optional<HitRecord> hits(const Ray &ray) const override;

    private:
        std::shared_ptr<IPrimitive> _primitive;
        Math::Vector3D _offset;
    };
}