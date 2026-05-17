/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerMaterial
*/

#pragma once
#include "../IMaterial.hpp"

namespace RayTracer {

    class CheckerMaterial : public IMaterial {
    public:
        CheckerMaterial(const Math::Color &even, const Math::Color &odd, double scale = 1.0);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override { return 1.0; }
        double getDiffuse()      const override { return 1.0; }
        double getReflectivity() const override { return 0.0; }
        std::unique_ptr<IMaterial> clone() const override;

    private:
        Math::Color _even;
        Math::Color _odd;
        double      _scale;
    };

}
