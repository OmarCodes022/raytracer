/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatMaterial
*/

#pragma once
#include "../IMaterial.hpp"

namespace RayTracer {

    class FlatMaterial : public IMaterial {
    public:
        FlatMaterial(const Math::Color &color,
                     double ambient = 1.0,
                     double diffuse = 1.0);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override;
        double getDiffuse()      const override;
        double getReflectivity() const override;
        std::unique_ptr<IMaterial> clone() const override;

    private:
        Math::Color _color;
        double _ambient;
        double _diffuse;
    };

}
