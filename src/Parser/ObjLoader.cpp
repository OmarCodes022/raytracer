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
#include <limits>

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
    std::vector<std::array<int, 3>> faces;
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
            for (size_t i = 1; i + 1 < indices.size(); i++)
                faces.push_back({indices[0], indices[i], (int)indices[i + 1]});
        }
    }

    if (faces.empty())
        throw std::runtime_error("OBJ file produced no triangles: " + path);

    // Compute bounding box center and shift all vertices to origin
    double minX = std::numeric_limits<double>::max(), maxX = std::numeric_limits<double>::lowest();
    double minY = std::numeric_limits<double>::max(), maxY = std::numeric_limits<double>::lowest();
    double minZ = std::numeric_limits<double>::max(), maxZ = std::numeric_limits<double>::lowest();
    for (const auto &v : vertices) {
        minX = std::min(minX, v.x); maxX = std::max(maxX, v.x);
        minY = std::min(minY, v.y); maxY = std::max(maxY, v.y);
        minZ = std::min(minZ, v.z); maxZ = std::max(maxZ, v.z);
    }
    double cx = (minX + maxX) * 0.5;
    double cy = (minY + maxY) * 0.5;
    double cz = (minZ + maxZ) * 0.5;
    for (auto &v : vertices)
        v = Math::Point3D(v.x - cx, v.y - cy, v.z - cz);

    std::vector<std::unique_ptr<RayTracer::IPrimitive>> triangles;
    for (const auto &f : faces) {
        triangles.push_back(std::make_unique<RayTracer::Triangle>(
            vertices[f[0]], vertices[f[1]], vertices[f[2]],
            mat->clone()
        ));
    }
    return triangles;
}
