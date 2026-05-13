/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#include "SceneParser.hpp"
#include "../RayTracer/Materials/FlatMaterial.hpp"
#include "../RayTracer/Materials/MetalMaterial.hpp"
#include <stdexcept>
#include <memory>

double Parser::SceneParser::getDouble(const libconfig::Setting &s, const char *key, double def)
{
    double dv = def;
    if (s.lookupValue(key, dv))
        return dv;
    int iv = 0;
    if (s.lookupValue(key, iv))
        return static_cast<double>(iv);
    return def;
}

int Parser::SceneParser::getInt(const libconfig::Setting &s, const char *key, int def)
{
    int iv = def;
    s.lookupValue(key, iv);
    return iv;
}

void Parser::SceneParser::require(const libconfig::Setting &s, const char *key, const char *context)
{
    if (!s.exists(key))
        throw std::runtime_error(
            std::string("missing '") + key + "' in " + context
        );
}

std::unique_ptr<RayTracer::IMaterial> Parser::SceneParser::parseMaterial(
    const libconfig::Setting &s, const std::string &ctx)
{
    require(s, "material", ctx.c_str());
    const libconfig::Setting &m = s["material"];
    std::string matCtx = ctx + ".material";

    require(m, "type",  matCtx.c_str());
    require(m, "color", matCtx.c_str());

    std::string type;
    m.lookupValue("type", type);

    int cr = getInt(m["color"], "r");
    int cg = getInt(m["color"], "g");
    int cb = getInt(m["color"], "b");
    Math::Color color(cr / 255.0, cg / 255.0, cb / 255.0);

    if (type == "flat")
        return std::make_unique<RayTracer::FlatMaterial>(color);
    if (type == "metal")
        return std::make_unique<RayTracer::MetalMaterial>(color);

    throw std::runtime_error("unknown material type '" + type + "' in " + matCtx);
}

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

    if (primNode.exists("spheres")) {
        const libconfig::Setting &list = primNode["spheres"];
        for (int i = 0; i < list.getLength(); i++) {
            const libconfig::Setting &s = list[i];
            std::string ctx = "spheres[" + std::to_string(i) + "]";
            require(s, "r", ctx.c_str());

            double x = getDouble(s, "x");
            double y = getDouble(s, "y");
            double z = getDouble(s, "z");
            double r = getDouble(s, "r");
            auto prim = std::make_unique<RayTracer::Sphere>(
                Math::Point3D(x, y, z), r, parseMaterial(s, ctx)
            );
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

    if (primNode.exists("planes")) {
        const libconfig::Setting &list = primNode["planes"];
        for (int i = 0; i < list.getLength(); i++) {
            const libconfig::Setting &s = list[i];
            std::string ctx = "planes[" + std::to_string(i) + "]";
            require(s, "axis",     ctx.c_str());
            require(s, "position", ctx.c_str());

            std::string axis;
            s.lookupValue("axis", axis);
            double position = getDouble(s, "position");

            Math::Point3D  planePoint(0, 0, 0);
            Math::Vector3D planeNormal(0, 0, 1);
            if (axis == "X") { planePoint = {position, 0, 0}; planeNormal = {1, 0, 0}; }
            else if (axis == "Y") { planePoint = {0, position, 0}; planeNormal = {0, 1, 0}; }
            else if (axis == "Z") { planePoint = {0, 0, position}; planeNormal = {0, 0, 1}; }
            else throw std::runtime_error("invalid axis '" + axis + "' in " + ctx + " — use X, Y or Z");

            auto prim = std::make_unique<RayTracer::Plane>(planePoint, planeNormal, parseMaterial(s, ctx));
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

    if (lightsNode.exists("directional")) {
        const libconfig::Setting &list = lightsNode["directional"];
        for (int i = 0; i < list.getLength(); i++) {
            const libconfig::Setting &d = list[i];
            double x         = getDouble(d, "x");
            double y         = getDouble(d, "y");
            double z         = getDouble(d, "z", -1.0);
            double intensity = getDouble(d, "intensity", 1.0);
            lights.push_back(
                std::make_unique<RayTracer::DirectionalLight>(Math::Vector3D(x, y, z), intensity)
            );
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
