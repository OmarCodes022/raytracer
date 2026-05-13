/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** DirectionalLightFactory
*/

#pragma once
#include "Factory/ILightFactory.hpp"

namespace Factory {

    class DirectionalLightFactory : public ILightFactory {
    public:
        std::unique_ptr<RayTracer::ILight> create(const libconfig::Setting &s) const override;
    };

}
