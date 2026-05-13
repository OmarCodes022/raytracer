/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** FlatMaterialFactory
*/

#pragma once
#include "Factory/IMaterialFactory.hpp"

namespace Factory {

    class FlatMaterialFactory : public IMaterialFactory {
    public:
        std::unique_ptr<RayTracer::IMaterial> create(const libconfig::Setting &s) const override;
    };

}
