/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Color
*/

#include "Color.hpp"
#include <algorithm>

Math::Color::Color(double r, double g, double b, double a)
    : r(r), g(g), b(b), a(a)
{
}

Math::Color Math::Color::operator+(const Color &other) const
{
    return {r + other.r, g + other.g, b + other.b, a};
}

Math::Color &Math::Color::operator+=(const Color &other)
{
    r += other.r;
    g += other.g;
    b += other.b;
    return *this;
}

Math::Color Math::Color::operator*(double factor) const
{
    return {r * factor, g * factor, b * factor, a};
}

Math::Color &Math::Color::operator*=(double factor)
{
    r *= factor;
    g *= factor;
    b *= factor;
    return *this;
}

Math::Color Math::Color::clamp() const
{
    return {
        std::clamp(r, 0.0, 255.0),
        std::clamp(g, 0.0, 255.0),
        std::clamp(b, 0.0, 255.0),
        std::clamp(a, 0.0, 255.0)
    };
}

void Math::Color::write(std::ostream &out) const
{
    Color c = clamp();
    out << static_cast<int>(c.r) << ' '
        << static_cast<int>(c.g) << ' '
        << static_cast<int>(c.b) << '\n';
}
