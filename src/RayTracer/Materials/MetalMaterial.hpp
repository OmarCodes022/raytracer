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
        MetalMaterial(const Math::Color &color, double specular = 0.9, double shininess = 64.0);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override;
        double getDiffuse()      const override;
        double getReflectivity() const override;
        double getSpecular()     const override { return _specular;  }
        double getShininess()    const override { return _shininess; }
        std::unique_ptr<IMaterial> clone() const override;

    private:
        Math::Color _color;
        double _specular;
        double _shininess;
    };

}
