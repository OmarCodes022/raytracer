/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#pragma once
#include <vector>
#include <ostream>
#include "Camera.hpp"
#include "Primitives/Sphere.hpp"
#include "Lights/AmbientLight.hpp"
#include "Lights/DirectionalLight.hpp"

namespace RayTracer {

    class Scene {
    public:
        Camera cam;
        std::vector<Sphere> spheres;
        AmbientLight ambient;
        std::vector<DirectionalLight> directionals;

        Scene();

        void render(std::ostream &out) const;
    };

}
