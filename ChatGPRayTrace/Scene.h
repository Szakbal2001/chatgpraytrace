#pragma once

#include "Camera.h"
#include <memory>
#include <optional>
#include <vector>

struct Material {
    Vec3 albedo;
    double specular = 0.4;
    double shininess = 48.0;
    double reflection = 0.0;
};

struct HitInfo {
    double t = 0.0;
    Vec3 point;
    Vec3 normal;
    Material material;
};

class Shape {
public:
    explicit Shape(Material material) : m_material(material) {}
    virtual ~Shape() = default;
    [[nodiscard]] virtual std::optional<HitInfo> Intersect(const Ray& ray) const = 0;

protected:
    Material m_material;
};

class Sphere final : public Shape {
public:
    Sphere(Vec3 center, double radius, Material material);
    [[nodiscard]] std::optional<HitInfo> Intersect(const Ray& ray) const override;

private:
    Vec3 m_center;
    double m_radius;
};

class Plane final : public Shape {
public:
    Plane(Vec3 point, Vec3 normal, Material material);
    [[nodiscard]] std::optional<HitInfo> Intersect(const Ray& ray) const override;

private:
    Vec3 m_point;
    Vec3 m_normal;
};

struct Light {
    Vec3 position;
    Vec3 color;
    double intensity = 1.0;
};

class Scene {
public:
    Scene();
    [[nodiscard]] std::optional<HitInfo> ClosestHit(const Ray& ray) const;
    [[nodiscard]] bool IsOccluded(const Ray& ray, double maxDistance) const;
    [[nodiscard]] const std::vector<Light>& Lights() const { return m_lights; }

private:
    std::vector<std::unique_ptr<Shape>> m_shapes;
    std::vector<Light> m_lights;
};
