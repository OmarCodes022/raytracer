/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#pragma once
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <libconfig.h++>
#include "RayTracer.hpp"
#include "Factory/Materials/IMaterialFactory.hpp"
#include "Factory/Primitives/IPrimitiveFactory.hpp"
#include "Factory/Lights/ILightFactory.hpp"

namespace Parser {

    struct RendererConfig {
        int samples  = 64;
        int maxDepth = 8;
    };

    class SceneParser {
    public:
        explicit SceneParser(const std::string &filename);

        RayTracer::Camera parseCamera() const;
        std::vector<std::unique_ptr<RayTracer::IPrimitive>> parsePrimitives() const;
        std::vector<std::unique_ptr<RayTracer::ILight>>     parseLights()     const;
        RendererConfig                                       parseRenderer()   const;

    private:
        libconfig::Config _cfg;
        std::map<std::string, std::unique_ptr<Factory::IMaterialFactory>>  _materialFactories;
        std::map<std::string, std::unique_ptr<Factory::IPrimitiveFactory>> _primitiveFactories;
        std::map<std::string, std::unique_ptr<Factory::ILightFactory>>     _lightFactories;

        std::unique_ptr<RayTracer::IMaterial> parseMaterial(
            const libconfig::Setting &s, const std::string &ctx) const;
    };

}
