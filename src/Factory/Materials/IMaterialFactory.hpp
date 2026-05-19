/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IMaterialFactory
*/

#pragma once
#include <memory>
#include <libconfig.h++>
#include "RayTracer/Materials/IMaterial.hpp"

namespace Factory {

    class IMaterialFactory {
    public:
        virtual ~IMaterialFactory() = default;
        virtual std::unique_ptr<RayTracer::IMaterial> create(const libconfig::Setting &s) const = 0;
    };

}
