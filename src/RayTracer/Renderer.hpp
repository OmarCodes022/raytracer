/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Renderer
*/

#pragma once
#include <ostream>
#include <vector>
#include <memory>
#include "Scene.hpp"
#include "RayTracer/Primitives/IPrimitive.hpp"

namespace RayTracer {

    class Renderer {
    public:
        Renderer(const Scene &scene, int samples = 64, int maxDepth = 8, bool shadows = true);

        void render(std::ostream &out) const;
        void renderPreview(std::ostream &out) const;

    private:
        Math::Color castRay(const Ray &ray, int depth, bool shadows) const;
        void        renderWithCamera(std::ostream &out, const Camera &cam,
                                     int samples, int depth, bool shadows) const;

        const Scene &_scene;
        int  _samples;
        int  _maxDepth;
        bool _shadows;

        std::unique_ptr<IPrimitive> _bvh;
        std::vector<const IPrimitive *> _unbounded;
    };

}
