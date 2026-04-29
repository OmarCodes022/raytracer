/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include "Math.hpp"
#include "RayTracer.hpp"
#include <iostream>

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

    RayTracer::Camera cam;
    RayTracer::Sphere sphere(Math::Point3D(0, 0, -1), 0.5, Math::Color(255, 64, 64));

    RayTracer::AmbientLight ambient(0.2);
    RayTracer::DirectionalLight directional(Math::Vector3D(-1, -1, -1), 0.8);

    std::cout << "P3\n" << cam.width << ' ' << cam.height << "\n255\n";

    for (int j = cam.height - 1; j >= 0; j--) {
        for (int i = 0; i < cam.width; i++) {
            RayTracer::Ray r = cam.rayForPixel(i, j);
            auto hit = sphere.hits(r);
            if (hit) {
                Math::Color lit = ambient.computeLight(hit->point, hit->normal, hit->color)
                                + directional.computeLight(hit->point, hit->normal, hit->color);
                lit.write(std::cout);
            } else {
                Math::Color(20, 20, 40).write(std::cout);
            }
        }
    }
    return 0;
}
