/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Scene
*/

#include "Scene.hpp"

void RayTracer::Scene::render(std::ostream &out) const
{
    out << "P3\n" << cam.width << ' ' << cam.height << "\n255\n";

    for (int j = cam.height - 1; j >= 0; j--) {
        for (int i = 0; i < cam.width; i++) {
            Ray r = cam.rayForPixel(i, j);

            std::optional<HitRecord> closest;
            for (const auto &primitive : primitives) {
                auto hit = primitive->hits(r);
                if (hit && (!closest || hit->t < closest->t))
                    closest = hit;
            }

            if (closest) {
                Math::Color lit(0, 0, 0);
                for (const auto &light : lights)
                    lit += light->computeLight(closest->point, closest->normal, *closest->material);
                lit.write(out);
            } else {
                Math::Color(20 / 255.0, 20 / 255.0, 40 / 255.0).write(out);
            }
        }
    }
}
