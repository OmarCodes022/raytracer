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
    };

}
