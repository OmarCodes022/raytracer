/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Renderer
*/

#pragma once
#include <ostream>
#include "Scene.hpp"

namespace RayTracer {

    class Renderer {
    public:
        Renderer(const Scene &scene, int samples = 64, int maxDepth = 8);

        void render(std::ostream &out) const;

    private:
        Math::Color castRay(const Ray &ray, int depth) const;

        const Scene &_scene;
        int _samples;
        int _maxDepth;
    };

}
