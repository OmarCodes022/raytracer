/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#pragma once
#include <vector>
#include <memory>
#include <ostream>
#include "Camera.hpp"
#include "IPrimitive.hpp"
#include "ILight.hpp"

namespace RayTracer {

    class Scene {
    public:
        Camera cam;
        std::vector<std::unique_ptr<IPrimitive>> primitives;
        std::vector<std::unique_ptr<ILight>>     lights;

        Scene() = default;

        void render(std::ostream &out) const;
    };

}
