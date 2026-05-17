/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PerlinMaterial
*/

#pragma once
#include "../IMaterial.hpp"

namespace RayTracer {

    class PerlinMaterial : public IMaterial {
    public:
        PerlinMaterial(const Math::Color &color1, const Math::Color &color2,
                       double frequency = 4.0, int octaves = 4);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override { return 1.0; }
        double getDiffuse()      const override { return 1.0; }
        double getReflectivity() const override { return 0.0; }
        std::unique_ptr<IMaterial> clone() const override;

    private:
        Math::Color _color1;
        Math::Color _color2;
        double      _frequency;
        int         _octaves;
    };

}
