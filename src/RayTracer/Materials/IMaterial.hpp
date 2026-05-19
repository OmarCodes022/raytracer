/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterial
*/

#pragma once
#include "Math.hpp"
#include "RayTracer/Ray.hpp"
#include <optional>

namespace RayTracer {

    struct HitRecord;

    struct ScatterRecord {
        Ray         scattered;
        Math::Color color;
    };

    class IMaterial {
    public:
        virtual ~IMaterial() = default;

        virtual Math::Color getColor(const Math::Point3D &point) const = 0;
        virtual double getAmbient()      const = 0;
        virtual double getDiffuse()      const = 0;
        virtual double getReflectivity() const = 0;
        virtual double getSpecular()     const { return 0.0;  }
        virtual double getShininess()    const { return 32.0; }

        virtual std::unique_ptr<IMaterial> clone() const = 0;

        // default: blends matte and mirror based on getReflectivity()
        virtual std::optional<ScatterRecord> scatter(const Ray &in, const HitRecord &hit) const;
    };

}
