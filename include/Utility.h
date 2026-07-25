#pragma once
#include <cmath>
#include <cstdlib>

// ---------------------------------------------------------------------------
// Utility.h
// Small math helpers shared across the whole project: a lightweight 2D
// vector type, random number helpers, and general numeric utilities.
// ---------------------------------------------------------------------------

struct Vec2
{
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}

    Vec2 operator+(const Vec2& o) const { return Vec2(x + o.x, y + o.y); }
    Vec2 operator-(const Vec2& o) const { return Vec2(x - o.x, y - o.y); }
    Vec2 operator*(float s) const { return Vec2(x * s, y * s); }

    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(float s) { x *= s; y *= s; return *this; }

    float length() const { return std::sqrt(x * x + y * y); }

    Vec2 normalized() const
    {
        float len = length();
        if (len < 1e-6f) return Vec2(0.0f, 0.0f);
        return Vec2(x / len, y / len);
    }
};

namespace Utility
{
    // Returns a random float in [minVal, maxVal].
    inline float randomFloat(float minVal, float maxVal)
    {
        float t = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
        return minVal + t * (maxVal - minVal);
    }

    // Returns a random int in [minVal, maxVal] inclusive.
    inline int randomInt(int minVal, int maxVal)
    {
        return minVal + std::rand() % (maxVal - minVal + 1);
    }

    inline float clamp(float value, float minVal, float maxVal)
    {
        if (value < minVal) return minVal;
        if (value > maxVal) return maxVal;
        return value;
    }

    inline float lerp(float a, float b, float t)
    {
        return a + (b - a) * t;
    }

    inline float distance(const Vec2& a, const Vec2& b)
    {
        return (a - b).length();
    }

    constexpr float PI = 3.14159265358979323846f;

    inline float degToRad(float deg) { return deg * PI / 180.0f; }
    inline float radToDeg(float rad) { return rad * 180.0f / PI; }
}
