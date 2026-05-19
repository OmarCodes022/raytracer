/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Renderer
*/

#include "Renderer.hpp"
#include "BVH.hpp"
#include "../Math/Random.hpp"

RayTracer::Renderer::Renderer(const Scene &scene, int samples, int maxDepth, bool shadows)
    : _scene(scene), _samples(samples), _maxDepth(maxDepth), _shadows(shadows)
{
    std::vector<const IPrimitive *> bounded;
    for (const auto &p : _scene.primitives) {
        if (p->boundingBox())
            bounded.push_back(p.get());
        else
            _unbounded.push_back(p.get());
    }
    if (!bounded.empty())
        _bvh = std::make_unique<BVH>(bounded, 0, bounded.size());
}

Math::Color RayTracer::Renderer::castRay(const Ray &ray, int depth, bool shadows) const
{
    if (depth <= 0)
        return Math::Color(0, 0, 0);

    std::optional<HitRecord> closest;
    auto keep = [&](std::optional<HitRecord> h) {
        if (h && (!closest || h->t < closest->t)) closest = h;
    };
    if (_bvh) keep(_bvh->hits(ray));
    for (const auto *p : _unbounded) keep(p->hits(ray));

    if (!closest) {
        double t = 0.5 * (ray.direction.normalize().y + 1.0);
        return Math::Color(1, 1, 1) * (1.0 - t) + Math::Color(0.5, 0.7, 1.0) * t;
    }

    Math::Color direct(0, 0, 0);
    for (const auto &light : _scene.lights) {
        if (shadows && light->castsShadow()) {
            Math::Vector3D shadowDir = light->shadowDirection(closest->point);
            Ray shadowRay(closest->point + closest->normal * 1e-4, shadowDir);
            bool inShadow = false;
            if (_bvh && _bvh->hits(shadowRay))
                inShadow = true;
            if (!inShadow) {
                for (const auto *p : _unbounded) {
                    auto hit = p->hits(shadowRay);
                    if (hit && hit->t > 1e-4) { inShadow = true; break; }
                }
            }
            if (inShadow)
                continue;
        }
        Math::Vector3D viewDir = (ray.origin - closest->point).normalize();
        direct += light->computeLight(closest->point, closest->normal, *closest->material, viewDir);
    }

    auto sr = closest->material->scatter(ray, *closest);
    if (!sr)
        return direct;

    Math::Color indirect = sr->color * castRay(sr->scattered, depth - 1, shadows);
    return direct + indirect;
}

void RayTracer::Renderer::renderWithCamera(
    std::ostream &out, const Camera &cam, int samples, int depth, bool shadows) const
{
    out << "P3\n" << cam.width << ' ' << cam.height << "\n255\n";
    for (int j = cam.height - 1; j >= 0; j--) {
        for (int i = 0; i < cam.width; i++) {
            Math::Color acc(0, 0, 0);
            for (int s = 0; s < samples; s++) {
                double u = (i + Math::randomDouble()) / (cam.width - 1);
                double v = (j + Math::randomDouble()) / (cam.height - 1);
                acc += castRay(cam.ray(u, v), depth, shadows);
            }
            (acc * (1.0 / samples)).write(out);
        }
    }
}

void RayTracer::Renderer::render(std::ostream &out) const
{
    renderWithCamera(out, _scene.cam, _samples, _maxDepth, _shadows);
}

void RayTracer::Renderer::renderPreview(std::ostream &out) const
{
    Camera previewCam = _scene.cam;
    previewCam.width  = std::max(1, _scene.cam.width  / 4);
    previewCam.height = std::max(1, _scene.cam.height / 4);
    previewCam.updateScreen();
    renderWithCamera(out, previewCam, 1, 1, false);
}
