/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ObjLoader
*/

#pragma once
#include "RayTracer/Primitives/IPrimitive.hpp"
#include "RayTracer/Materials/IMaterial.hpp"
#include <vector>
#include <memory>
#include <string>

namespace Parser {

    std::vector<std::unique_ptr<RayTracer::IPrimitive>> loadObj(
        const std::string &path,
        std::unique_ptr<RayTracer::IMaterial> mat
    );

}
