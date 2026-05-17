/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** PerlinMaterialFactory
*/

#pragma once
#include "Factory/IMaterialFactory.hpp"

namespace Factory {

    class PerlinMaterialFactory : public IMaterialFactory {
    public:
        std::unique_ptr<RayTracer::IMaterial> create(const libconfig::Setting &s) const override;
    };

}
