/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include "Math.hpp"
#include "RayTracer.hpp"
#include <iostream>

void write_color(const Math::Vector3D &color)
{
    std::cout << static_cast<int>(color.x) << ' '
              << static_cast<int>(color.y) << ' '
              << static_cast<int>(color.z) << '\n';
}

int main()
{
    const int width = 400;
    const int height = 400;

    RayTracer::Camera cam;
    RayTracer::Sphere sphere(Math::Point3D(0, 0, -1), 0.5);

    std::cout << "P3\n" << width << ' ' << height << "\n255\n";

    for (int j = height - 1; j >= 0; j--) {
        for (int i = 0; i < width; i++) {
            double u = double(i) / (width - 1);
            double v = double(j) / (height - 1);
            RayTracer::Ray r = cam.ray(u, v);
            if (sphere.hits(r)) {
                write_color(Math::Vector3D(255, 0, 0));
            } else {
                write_color(Math::Vector3D(0, 0, 255));
            }
        }
    }
    return 0;
}
