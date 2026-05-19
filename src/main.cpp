/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include "Math.hpp"
#include "RayTracer.hpp"
#include "Parser/SceneParser.hpp"
#include <iostream>
#include <fstream>

static void usage(const char *prog)
{
    std::cerr << "USAGE: " << prog << " <scene_file>\n";
}

int main(int argc, char *argv[])
{
    if (argc == 2 && std::string(argv[1]) == "--help") {
        usage(argv[0]);
        return 0;
    }
    if (argc != 2) {
        usage(argv[0]);
        std::cerr << "Error: expected exactly one argument\n";
        return 84;
    }

    try {
        Parser::SceneParser parser(argv[1]);
        RayTracer::Scene scene;
        scene.cam        = parser.parseCamera();
        scene.primitives = parser.parsePrimitives();
        scene.lights     = parser.parseLights();
        auto cfg = parser.parseRenderer();
        RayTracer::Renderer renderer(scene, cfg.samples, cfg.maxDepth);

        std::ofstream previewFile("preview.ppm");
        renderer.renderPreview(previewFile);
        std::cerr << "Preview written to preview.ppm\n";

        renderer.render(std::cout);
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 84;
    }
    return 0;
}
