/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** SceneParser
*/

#include "SceneParser.hpp"
#include <stdexcept>
#include <vector>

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

    if (camera.exists("position")) {
        const libconfig::Setting &pos = camera["position"];
        cam.origin = Math::Point3D(getDouble(pos, "x"), getDouble(pos, "y"), getDouble(pos, "z"));
    }

    return cam;
}

std::vector<RayTracer::Sphere> Parser::SceneParser::parseSpheres() const
{
    std::vector<RayTracer::Sphere> spheres;

    const libconfig::Setting &root = _cfg.getRoot();
    if (!root.exists("primitives"))
        return spheres;

    const libconfig::Setting &primitives = root["primitives"];
    if (!primitives.exists("spheres"))
        return spheres;

    const libconfig::Setting &list = primitives["spheres"];
    for (int i = 0; i < list.getLength(); i++) {
        const libconfig::Setting &s = list[i];
        std::string ctx = "spheres[" + std::to_string(i) + "]";
        require(s, "r",     ctx.c_str());
        require(s, "color", ctx.c_str());
        require(s["color"], "r", (ctx + ".color").c_str());
        require(s["color"], "g", (ctx + ".color").c_str());
        require(s["color"], "b", (ctx + ".color").c_str());

        double x = getDouble(s, "x");
        double y = getDouble(s, "y");
        double z = getDouble(s, "z");
        double r = getDouble(s, "r");
        int cr = getInt(s["color"], "r");
        int cg = getInt(s["color"], "g");
        int cb = getInt(s["color"], "b");
        spheres.emplace_back(Math::Point3D(x, y, z), r, Math::Color(cr, cg, cb));
    }
    return spheres;
}

RayTracer::AmbientLight Parser::SceneParser::parseAmbientLight() const
{
    double intensity = 0.0;

    const libconfig::Setting &root = _cfg.getRoot();
    if (root.exists("lights"))
        intensity = getDouble(root["lights"], "ambient");

    return RayTracer::AmbientLight(intensity);
}

std::vector<RayTracer::DirectionalLight> Parser::SceneParser::parseDirectionalLights() const
{
    std::vector<RayTracer::DirectionalLight> lights;

    const libconfig::Setting &root = _cfg.getRoot();
    if (!root.exists("lights"))
        return lights;

    const libconfig::Setting &lightsNode = root["lights"];
    if (!lightsNode.exists("directional"))
        return lights;

    const libconfig::Setting &list = lightsNode["directional"];
    for (int i = 0; i < list.getLength(); i++) {
        const libconfig::Setting &d = list[i];
        double x         = getDouble(d, "x");
        double y         = getDouble(d, "y");
        double z         = getDouble(d, "z", -1.0);
        double intensity = getDouble(d, "intensity", 1.0);
        lights.emplace_back(Math::Vector3D(x, y, z), intensity);
    }
    return lights;
}
