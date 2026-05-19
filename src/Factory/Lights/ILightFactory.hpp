/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ILightFactory
*/

#pragma once
#include <memory>
#include <libconfig.h++>
#include "RayTracer/Lights/ILight.hpp"

namespace Factory {

    class ILightFactory {
    public:
        virtual ~ILightFactory() = default;
        virtual std::unique_ptr<RayTracer::ILight> create(const libconfig::Setting &s) const = 0;
    };

}
