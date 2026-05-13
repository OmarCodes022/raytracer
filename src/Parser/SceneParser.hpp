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
#include <libconfig.h++>
#include "RayTracer.hpp"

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

        static double getDouble(const libconfig::Setting &s, const char *key, double def = 0.0);
        static int    getInt   (const libconfig::Setting &s, const char *key, int    def = 0);
        static void   require  (const libconfig::Setting &s, const char *key, const char *context);
        static std::unique_ptr<RayTracer::IMaterial> parseMaterial(const libconfig::Setting &s, const std::string &ctx);
    };

}
