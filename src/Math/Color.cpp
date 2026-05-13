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

Math::Color Math::Color::operator*(const Color &other) const
{
    return {r * other.r, g * other.g, b * other.b, a};
}

Math::Color Math::Color::clamp() const
{
    return {
        std::max(0.0, r),
        std::max(0.0, g),
        std::max(0.0, b),
        std::clamp(a, 0.0, 1.0)
    };
}

void Math::Color::write(std::ostream &out) const
{
    auto tonemap = [](double x) {
        x = std::max(0.0, x);       // no negative light
        x = x / (x + 1.0);         // Reinhard: compress HDR into [0,1]
        return std::pow(x, 1.0 / 2.2); // gamma correction for monitor output
    };

    // 255.999 avoids float imprecision dropping 255 to 254
    out << static_cast<int>(tonemap(r) * 255.999) << ' '
        << static_cast<int>(tonemap(g) * 255.999) << ' '
        << static_cast<int>(tonemap(b) * 255.999) << '\n';
}
