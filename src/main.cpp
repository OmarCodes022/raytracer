/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** main
*/

#include "Math.hpp"
#include "RayTracer.hpp"
#include "iostream"

int main()
{
    Math::Vector3D v(1, 2, 3);
    Math::Point3D point(6, 7, 8);

    std::cout << "Vector: " << v.x << ", " << v.y << ", " << v.z << std::endl;
    std::cout << "Point: " << point.x << ", " << point.y << ", " << point.z << std::endl;

    Math::Point3D result = point + v;
    std::cout << result.x << ", " << result.y << ", " << result.z << std::endl;
}