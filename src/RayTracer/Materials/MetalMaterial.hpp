/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** MetalMaterial
*/

#pragma once
#include "../IMaterial.hpp"

namespace RayTracer {

    class MetalMaterial : public IMaterial {
    public:
        explicit MetalMaterial(const Math::Color &color);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override;
        double getDiffuse()      const override;
        double getReflectivity() const override;
        std::unique_ptr<IMaterial> clone() const override;

    private:
        Math::Color _color;
    };

}
