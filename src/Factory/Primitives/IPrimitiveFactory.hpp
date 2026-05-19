/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** IPrimitiveFactory
*/

#pragma once
#include <memory>
#include <libconfig.h++>
#include "RayTracer/Primitives/IPrimitive.hpp"
#include "RayTracer/Materials/IMaterial.hpp"

namespace Factory {

    class IPrimitiveFactory {
    public:
        virtual ~IPrimitiveFactory() = default;
        virtual std::unique_ptr<RayTracer::IPrimitive> create(
            const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const = 0;
    };

}
