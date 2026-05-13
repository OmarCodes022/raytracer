/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** CheckerMaterialFactory
*/

#pragma once
#include "Factory/IMaterialFactory.hpp"

namespace Factory {

    class CheckerMaterialFactory : public IMaterialFactory {
    public:
        std::unique_ptr<RayTracer::IMaterial> create(const libconfig::Setting &s) const override;
    };

}
