/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#include "Scene.hpp"
#include <optional>
#include <iostream>

RayTracer::Scene::Scene()
    : ambient(0.0)
{
}

void RayTracer::Scene::render(std::ostream &out) const
{
    out << "P3\n" << cam.width << ' ' << cam.height << "\n255\n";

    for (int j = cam.height - 1; j >= 0; j--) {
        for (int i = 0; i < cam.width; i++) {
            Ray r = cam.rayForPixel(i, j);

            std::optional<HitRecord> closest;
            for (const auto &sphere : spheres) {
                auto hit = sphere.hits(r);
                if (hit && (!closest || hit->t < closest->t))
                    closest = hit;
            }

            if (closest) {
                Math::Color lit = ambient.computeLight(closest->point, closest->normal, closest->color);
                for (const auto &light : directionals)
                    lit += light.computeLight(closest->point, closest->normal, closest->color);
                lit.write(out);
            } else {
                Math::Color(20, 20, 40).write(out);
            }
        }
    }
}
