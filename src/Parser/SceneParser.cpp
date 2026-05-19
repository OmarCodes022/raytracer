/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#include "SceneParser.hpp"
#include "ConfigHelper.hpp"
#include "Factory/Materials/FlatMaterialFactory.hpp"
#include "Factory/Materials/MetalMaterialFactory.hpp"
#include "Factory/Materials/CheckerMaterialFactory.hpp"
#include "Factory/Materials/GlossyMaterialFactory.hpp"
#include "Factory/Materials/GlassMaterialFactory.hpp"
#include "Factory/Materials/PerlinMaterialFactory.hpp"
#include "Factory/Primitives/SphereFactory.hpp"
#include "Factory/Primitives/PlaneFactory.hpp"
#include "Factory/Primitives/CylinderFactory.hpp"
#include "Factory/Primitives/ConeFactory.hpp"
#include "Factory/Primitives/TriangleFactory.hpp"
#include "Factory/Lights/DirectionalLightFactory.hpp"
#include "ObjLoader.hpp"
#include <stdexcept>
#include <memory>


Parser::SceneParser::SceneParser(const std::string &filename)
{
    try {
        _cfg.readFile(filename.c_str());
    } catch (const libconfig::FileIOException &) {
        throw std::runtime_error("Cannot open scene file: " + filename);
    } catch (const libconfig::ParseException &e) {
        throw std::runtime_error(
            std::string("Parse error in ") + e.getFile() +
            " at line " + std::to_string(e.getLine()) +
            ": " + e.getError()
        );
    }
    _materialFactories["flat"]     = std::make_unique<Factory::FlatMaterialFactory>();
    _materialFactories["metal"]    = std::make_unique<Factory::MetalMaterialFactory>();
    _materialFactories["checker"]  = std::make_unique<Factory::CheckerMaterialFactory>();
    _materialFactories["glossy"]   = std::make_unique<Factory::GlossyMaterialFactory>();
    _materialFactories["glass"]    = std::make_unique<Factory::GlassMaterialFactory>();
    _materialFactories["perlin"]   = std::make_unique<Factory::PerlinMaterialFactory>();
    _primitiveFactories["spheres"] = std::make_unique<Factory::SphereFactory>();
    _primitiveFactories["planes"]  = std::make_unique<Factory::PlaneFactory>();
    _primitiveFactories["cylinders"]  = std::make_unique<Factory::CylinderFactory>();
    _primitiveFactories["cones"]  = std::make_unique<Factory::ConeFactory>();
    _primitiveFactories["triangles"]  = std::make_unique<Factory::TriangleFactory>();
    _lightFactories["directional"] = std::make_unique<Factory::DirectionalLightFactory>();
}

std::unique_ptr<RayTracer::IMaterial> Parser::SceneParser::parseMaterial(
    const libconfig::Setting &s, const std::string &ctx) const
{
    require(s, "material", ctx.c_str());
    const libconfig::Setting &m = s["material"];
    std::string matCtx = ctx + ".material";

    require(m, "type", matCtx.c_str());
    std::string type;
    m.lookupValue("type", type);

    auto it = _materialFactories.find(type);
    if (it == _materialFactories.end())
        throw std::runtime_error("unknown material type '" + type + "' in " + matCtx);
    return it->second->create(m);
}

RayTracer::Camera Parser::SceneParser::parseCamera() const
{
    RayTracer::Camera cam;

    const libconfig::Setting &root = _cfg.getRoot();
    require(root, "camera", "scene file");

    const libconfig::Setting &camera = root["camera"];
    require(camera, "resolution", "camera");

    const libconfig::Setting &res = camera["resolution"];
    require(res, "width",  "camera.resolution");
    require(res, "height", "camera.resolution");
    res.lookupValue("width",  cam.width);
    res.lookupValue("height", cam.height);

    if (camera.exists("position")) {
        const libconfig::Setting &pos = camera["position"];
        cam.origin = Math::Point3D(getDouble(pos, "x"), getDouble(pos, "y"), getDouble(pos, "z"));
    }

    if (camera.exists("rotation")) {
        const libconfig::Setting &rot = camera["rotation"];
        cam.rotation = Math::Vector3D(getDouble(rot, "x"), getDouble(rot, "y"), getDouble(rot, "z"));
    }

    cam.fieldOfView = getDouble(camera, "fieldOfView", 72.0);
    cam.updateScreen();

    return cam;
}

std::vector<std::unique_ptr<RayTracer::IPrimitive>> Parser::SceneParser::parsePrimitives() const
{
    std::vector<std::unique_ptr<RayTracer::IPrimitive>> primitives;

    const libconfig::Setting &root = _cfg.getRoot();
    if (!root.exists("primitives"))
        return primitives;

    const libconfig::Setting &primNode = root["primitives"];

    for (const auto &[key, factory] : _primitiveFactories) {
        if (!primNode.exists(key.c_str()))
            continue;
        const libconfig::Setting &list = primNode[key.c_str()];
        for (int i = 0; i < list.getLength(); i++) {
            const libconfig::Setting &s = list[i];
            std::string ctx = key + "[" + std::to_string(i) + "]";
            auto mat  = parseMaterial(s, ctx);
            auto prim = factory->create(s, std::move(mat));

            if (s.exists("rotate")) {
                double rx = getDouble(s["rotate"], "x");
                double ry = getDouble(s["rotate"], "y");
                double rz = getDouble(s["rotate"], "z");
                prim = std::make_unique<RayTracer::Rotation>(std::move(prim), rx, ry, rz);
            }
            if (s.exists("translate")) {
                double tx = getDouble(s["translate"], "x");
                double ty = getDouble(s["translate"], "y");
                double tz = getDouble(s["translate"], "z");
                primitives.push_back(std::make_unique<RayTracer::Translation>(
                    std::move(prim), Math::Vector3D(tx, ty, tz)
                ));
            } else {
                primitives.push_back(std::move(prim));
            }
        }
    }

    if (primNode.exists("imports")) {
        const libconfig::Setting &list = primNode["imports"];
        for (int i = 0; i < list.getLength(); i++) {
            const libconfig::Setting &s = list[i];
            std::string ctx = "import[" + std::to_string(i) + "]";
            require(s, "file", ctx.c_str());
            std::string path;
            s.lookupValue("file", path);

            SceneParser subParser(path);
            auto subPrims = subParser.parsePrimitives();

            for (auto &p : subPrims) {
                if (s.exists("rotate")) {
                    double rx = getDouble(s["rotate"], "x");
                    double ry = getDouble(s["rotate"], "y");
                    double rz = getDouble(s["rotate"], "z");
                    p = std::make_unique<RayTracer::Rotation>(std::move(p), rx, ry, rz);
                }
                if (s.exists("translate")) {
                    double tx = getDouble(s["translate"], "x");
                    double ty = getDouble(s["translate"], "y");
                    double tz = getDouble(s["translate"], "z");
                    p = std::make_unique<RayTracer::Translation>(
                        std::move(p), Math::Vector3D(tx, ty, tz));
                }
                primitives.push_back(std::move(p));
            }
        }
    }

    if (primNode.exists("meshes")) {
        const libconfig::Setting &list = primNode["meshes"];
        for (int i = 0; i < list.getLength(); i++) {
            const libconfig::Setting &s = list[i];
            std::string ctx = "mesh[" + std::to_string(i) + "]";
            require(s, "file", ctx.c_str());
            std::string path;
            s.lookupValue("file", path);
            auto mat  = parseMaterial(s, ctx);
            auto tris = Parser::loadObj(path, std::move(mat));

            for (auto &tri : tris) {
                if (s.exists("rotate")) {
                    double rx = getDouble(s["rotate"], "x");
                    double ry = getDouble(s["rotate"], "y");
                    double rz = getDouble(s["rotate"], "z");
                    tri = std::make_unique<RayTracer::Rotation>(std::move(tri), rx, ry, rz);
                }
                if (s.exists("translate")) {
                    double tx = getDouble(s["translate"], "x");
                    double ty = getDouble(s["translate"], "y");
                    double tz = getDouble(s["translate"], "z");
                    tri = std::make_unique<RayTracer::Translation>(
                        std::move(tri), Math::Vector3D(tx, ty, tz));
                }
                primitives.push_back(std::move(tri));
            }
        }
    }

    return primitives;
}

std::vector<std::unique_ptr<RayTracer::ILight>> Parser::SceneParser::parseLights() const
{
    std::vector<std::unique_ptr<RayTracer::ILight>> lights;

    const libconfig::Setting &root = _cfg.getRoot();
    if (!root.exists("lights"))
        return lights;

    const libconfig::Setting &lightsNode = root["lights"];

    if (lightsNode.exists("ambient")) {
        double intensity = getDouble(lightsNode, "ambient");
        lights.push_back(std::make_unique<RayTracer::AmbientLight>(intensity));
    }

    for (const auto &[key, factory] : _lightFactories) {
        if (!lightsNode.exists(key.c_str()))
            continue;
        const libconfig::Setting &list = lightsNode[key.c_str()];
        for (int i = 0; i < list.getLength(); i++) {
            lights.push_back(factory->create(list[i]));
        }
    }

    return lights;
}

Parser::RendererConfig Parser::SceneParser::parseRenderer() const
{
    RendererConfig cfg;
    const libconfig::Setting &root = _cfg.getRoot();
    if (!root.exists("renderer"))
        return cfg;
    const libconfig::Setting &r = root["renderer"];
    cfg.samples  = getInt(r, "samples",  cfg.samples);
    cfg.maxDepth = getInt(r, "maxDepth", cfg.maxDepth);
    return cfg;
}
