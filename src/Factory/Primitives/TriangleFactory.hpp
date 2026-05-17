/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TriangleFactory
*/

#pragma once
#include "Factory/IPrimitiveFactory.hpp"

namespace Factory {

    class TriangleFactory : public IPrimitiveFactory {
    public:
        std::unique_ptr<RayTracer::IPrimitive> create(
            const libconfig::Setting &s, std::unique_ptr<RayTracer::IMaterial> mat) const override;
    };

}
