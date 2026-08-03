#pragma once

#include <algorithm>
#include <cmath>

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    constexpr Vec3() = default;
    constexpr Vec3(double xValue, double yValue, double zValue) : x(xValue), y(yValue), z(zValue) {}

    [[nodiscard]] constexpr Vec3 operator-() const { return {-x, -y, -z}; }
    [[nodiscard]] constexpr Vec3 operator+(const Vec3& other) const { return {x + other.x, y + other.y, z + other.z}; }
    [[nodiscard]] constexpr Vec3 operator-(const Vec3& other) const { return {x - other.x, y - other.y, z - other.z}; }
    [[nodiscard]] constexpr Vec3 operator*(double scalar) const { return {x * scalar, y * scalar, z * scalar}; }
    [[nodiscard]] constexpr Vec3 operator/(double scalar) const { return {x / scalar, y / scalar, z / scalar}; }
    [[nodiscard]] constexpr Vec3 operator*(const Vec3& other) const { return {x * other.x, y * other.y, z * other.z}; }

    Vec3& operator+=(const Vec3& other) { x += other.x; y += other.y; z += other.z; return *this; }
};

[[nodiscard]] constexpr Vec3 operator*(double scalar, const Vec3& value) { return value * scalar; }
[[nodiscard]] constexpr double Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
[[nodiscard]] constexpr Vec3 Cross(const Vec3& a, const Vec3& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
[[nodiscard]] inline double Length(const Vec3& value) { return std::sqrt(Dot(value, value)); }
[[nodiscard]] inline Vec3 Normalize(const Vec3& value) { const double len = Length(value); return len > 0.0 ? value / len : Vec3{}; }
[[nodiscard]] inline Vec3 Reflect(const Vec3& incoming, const Vec3& normal) { return incoming - 2.0 * Dot(incoming, normal) * normal; }
[[nodiscard]] inline double Clamp01(double value) { return std::clamp(value, 0.0, 1.0); }
[[nodiscard]] inline Vec3 Clamp01(const Vec3& value) { return {Clamp01(value.x), Clamp01(value.y), Clamp01(value.z)}; }
