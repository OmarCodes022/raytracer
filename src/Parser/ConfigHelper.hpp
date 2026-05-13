/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ConfigHelper
*/

#pragma once
#include <libconfig.h++>
#include <stdexcept>
#include <string>

namespace Parser {

    inline double getDouble(const libconfig::Setting &s, const char *key, double def = 0.0)
    {
        double dv = def;
        if (s.lookupValue(key, dv))
            return dv;
        int iv = 0;
        if (s.lookupValue(key, iv))
            return static_cast<double>(iv);
        return def;
    }

    inline int getInt(const libconfig::Setting &s, const char *key, int def = 0)
    {
        int iv = def;
        s.lookupValue(key, iv);
        return iv;
    }

    inline void require(const libconfig::Setting &s, const char *key, const char *context)
    {
        if (!s.exists(key))
            throw std::runtime_error(
                std::string("missing '") + key + "' in " + context
            );
    }

}
