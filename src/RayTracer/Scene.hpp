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
#include "Sphere.hpp"
#include "AmbientLight.hpp"
#include "DirectionalLight.hpp"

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
