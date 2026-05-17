/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlassMaterial
*/

#pragma once
#include "../IMaterial.hpp"

namespace RayTracer {

    class GlassMaterial : public IMaterial {
    public:
        explicit GlassMaterial(double ior = 1.5);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override { return 0.0; }
        double getDiffuse()      const override { return 0.0; }
        double getReflectivity() const override { return 0.0; }
        std::unique_ptr<IMaterial> clone() const override;

        std::optional<ScatterRecord> scatter(const Ray &in, const HitRecord &hit) const override;

    private:
        double _ior;
    };

}
