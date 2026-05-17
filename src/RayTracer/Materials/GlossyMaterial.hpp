/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** GlossyMaterial
*/

#pragma once
#include "../IMaterial.hpp"

namespace RayTracer {

    class GlossyMaterial : public IMaterial {
    public:
        GlossyMaterial(const Math::Color &color, double reflectivity,
                       double ambient = 1.0, double diffuse = 1.0,
                       double specular = 0.3, double shininess = 32.0);

        Math::Color getColor(const Math::Point3D &point) const override;
        double getAmbient()      const override;
        double getDiffuse()      const override;
        double getReflectivity() const override;
        double getSpecular()     const override { return _specular;  }
        double getShininess()    const override { return _shininess; }
        std::unique_ptr<IMaterial> clone() const override;

    private:
        Math::Color _color;
        double _ambient;
        double _diffuse;
        double _reflectivity;
        double _specular;
        double _shininess;
    };

}
