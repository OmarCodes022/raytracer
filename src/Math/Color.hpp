/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Color
*/

#pragma once
#include <ostream>
#include <cmath>

namespace Math {

    class Color {
    public:
        double r;
        double g;
        double b;
        double a;

        Color() = default;
        Color(double r, double g, double b, double a = 1.0);
        ~Color() = default;

        Color operator+(const Color &other) const;
        Color &operator+=(const Color &other);
        Color operator*(double factor) const;
        Color &operator*=(double factor);
        Color operator*(const Color &other) const;

        Color clamp() const;
        void write(std::ostream &out) const;
    };

}
