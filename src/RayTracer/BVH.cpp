/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** BVH
*/

#include "BVH.hpp"
#include <algorithm>
#include <cmath>

namespace {

    class BVHLeaf : public RayTracer::IPrimitive {
    public:
        explicit BVHLeaf(const RayTracer::IPrimitive *p) : _p(p) {}

        std::optional<RayTracer::HitRecord> hits(const RayTracer::Ray &ray) const override
        {
            return _p->hits(ray);
        }

        std::optional<RayTracer::AABB> boundingBox() const override
        {
            return _p->boundingBox();
        }

    private:
        const RayTracer::IPrimitive *_p;
    };

}

RayTracer::BVH::BVH(std::vector<const IPrimitive *> &prims, size_t start, size_t end)
{
    // Compute merged AABB of all prims in [start, end)
    _box = *prims[start]->boundingBox();
    for (size_t i = start + 1; i < end; i++)
        _box = AABB::merge(_box, *prims[i]->boundingBox());

    size_t count = end - start;

    if (count == 1) {
        _left  = std::make_unique<BVHLeaf>(prims[start]);
        _right = nullptr;
        return;
    }
    if (count == 2) {
        _left  = std::make_unique<BVHLeaf>(prims[start]);
        _right = std::make_unique<BVHLeaf>(prims[start + 1]);
        return;
    }

    // Split on longest axis
    Math::Vector3D extent = _box.max - _box.min;
    int axis = 0;
    if (extent.y > extent.x) axis = 1;
    if (extent.z > (axis == 0 ? extent.x : extent.y)) axis = 2;

    auto centroid = [axis](const IPrimitive *p) {
        auto b = p->boundingBox();
        if (axis == 0) return (b->min.x + b->max.x) * 0.5;
        if (axis == 1) return (b->min.y + b->max.y) * 0.5;
        return (b->min.z + b->max.z) * 0.5;
    };

    std::sort(prims.begin() + start, prims.begin() + end,
        [&](const IPrimitive *a, const IPrimitive *b) {
            return centroid(a) < centroid(b);
        });

    size_t mid = start + count / 2;
    _left  = std::make_unique<BVH>(prims, start, mid);
    _right = std::make_unique<BVH>(prims, mid, end);
}

std::optional<RayTracer::HitRecord> RayTracer::BVH::hits(const Ray &ray) const
{
    if (!_box.hit(ray, 1e-4, 1e30))
        return std::nullopt;

    auto lHit = _left->hits(ray);
    auto rHit = _right ? _right->hits(ray) : std::nullopt;

    if (lHit && rHit)
        return (lHit->t < rHit->t) ? lHit : rHit;
    return lHit ? lHit : rHit;
}

std::optional<RayTracer::AABB> RayTracer::BVH::boundingBox() const
{
    return _box;
}
