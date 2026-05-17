/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ObjLoader
*/

#include "ObjLoader.hpp"
#include "RayTracer/Primitives/Triangle.hpp"
#include "Math/Point3D.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

// Parse the vertex index from a face token (handles v, v/t, v//n, v/t/n)
static int parseVertexIndex(const std::string &token)
{
    return std::stoi(token.substr(0, token.find('/')));
}

std::vector<std::unique_ptr<RayTracer::IPrimitive>> Parser::loadObj(
    const std::string &path,
    std::unique_ptr<RayTracer::IMaterial> mat)
{
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("Cannot open OBJ file: " + path);

    std::vector<Math::Point3D> vertices;
    std::vector<std::unique_ptr<RayTracer::IPrimitive>> triangles;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream ss(line);
        std::string token;
        ss >> token;

        if (token == "v") {
            double x, y, z;
            ss >> x >> y >> z;
            vertices.emplace_back(x, y, z);
        } else if (token == "f") {
            std::vector<int> indices;
            std::string t;
            while (ss >> t)
                indices.push_back(parseVertexIndex(t) - 1);

            // Fan triangulation: works for triangles and convex polygons
            for (size_t i = 1; i + 1 < indices.size(); i++) {
                triangles.push_back(std::make_unique<RayTracer::Triangle>(
                    vertices[indices[0]],
                    vertices[indices[i]],
                    vertices[indices[i + 1]],
                    mat->clone()
                ));
            }
        }
    }

    if (triangles.empty())
        throw std::runtime_error("OBJ file produced no triangles: " + path);

    return triangles;
}
