/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#pragma once
#include <string>
#include <vector>
#include <libconfig.h++>
#include "RayTracer.hpp"

namespace Parser {

    class SceneParser {
    public:
        explicit SceneParser(const std::string &filename);

        RayTracer::Camera                        parseCamera()           const;
        std::vector<RayTracer::Sphere>           parseSpheres()          const;
        RayTracer::AmbientLight                  parseAmbientLight()     const;
        std::vector<RayTracer::DirectionalLight> parseDirectionalLights() const;

    private:
        libconfig::Config _cfg;

        static double getDouble(const libconfig::Setting &s, const char *key, double def = 0.0);
        static int    getInt   (const libconfig::Setting &s, const char *key, int    def = 0);
        static void   require  (const libconfig::Setting &s, const char *key, const char *context);
    };

}
