/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Renderer
*/

#include "Renderer.hpp"
#include "../Math/Random.hpp"

RayTracer::Renderer::Renderer(const Scene &scene, int samples, int maxDepth)
    : _scene(scene), _samples(samples), _maxDepth(maxDepth)
{
}

Math::Color RayTracer::Renderer::castRay(const Ray &ray, int depth) const
{
    if (depth <= 0)
        return Math::Color(0, 0, 0);

    std::optional<HitRecord> closest;
    for (const auto &primitive : _scene.primitives) {
        auto hit = primitive->hits(ray);
        if (hit && (!closest || hit->t < closest->t))
            closest = hit;
    }

    if (!closest) {
        // sky gradient background
        double t = 0.5 * (ray.direction.normalize().y + 1.0);
        return Math::Color(1, 1, 1) * (1.0 - t) + Math::Color(0.5, 0.7, 1.0) * t;
    }

    // direct lighting with shadow test
    Math::Color direct(0, 0, 0);
    for (const auto &light : _scene.lights) {
        if (light->castsShadow()) {
            Math::Vector3D shadowDir = light->shadowDirection(closest->point);
            Ray shadowRay(closest->point + closest->normal * 1e-4, shadowDir);
            bool inShadow = false;
            for (const auto &prim : _scene.primitives) {
                auto hit = prim->hits(shadowRay);
                if (hit && hit->t > 1e-4) {
                    inShadow = true;
                    break;
                }
            }
            if (inShadow)
                continue;
        }
        Math::Vector3D viewDir = (ray.origin - closest->point).normalize();
        direct += light->computeLight(closest->point, closest->normal, *closest->material, viewDir);
    }

    // indirect bounce
    auto sr = closest->material->scatter(ray, *closest);
    if (!sr)
        return direct;

    Math::Color indirect = sr->color * castRay(sr->scattered, depth - 1);
    return direct + indirect;
}

void RayTracer::Renderer::render(std::ostream &out) const
{
    const Camera &cam = _scene.cam;
    out << "P3\n" << cam.width << ' ' << cam.height << "\n255\n";

    for (int j = cam.height - 1; j >= 0; j--) {
        for (int i = 0; i < cam.width; i++) {
            Math::Color acc(0, 0, 0);
            for (int s = 0; s < _samples; s++) {
                // jitter within the pixel
                double u = (i + Math::randomDouble()) / (cam.width - 1);
                double v = (j + Math::randomDouble()) / (cam.height - 1);
                acc += castRay(cam.ray(u, v), _maxDepth);
            }
            (acc * (1.0 / _samples)).write(out);
        }
    }
}
