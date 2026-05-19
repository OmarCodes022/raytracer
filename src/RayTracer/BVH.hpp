/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** BVH
*/

#pragma once
#include "Primitives/IPrimitive.hpp"
#include <vector>
#include <memory>

namespace RayTracer {

    class BVH : public IPrimitive {
    public:
        BVH(std::vector<const IPrimitive *> &prims, size_t start, size_t end);

        std::optional<HitRecord> hits(const Ray &ray) const override;
        std::optional<AABB>      boundingBox()        const override;

    private:
        std::unique_ptr<IPrimitive> _left;
        std::unique_ptr<IPrimitive> _right;
        AABB _box;
    };

}
