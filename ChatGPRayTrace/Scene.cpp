#include "Scene.h"

#include <limits>
#include <memory>

namespace {
constexpr double kEpsilon = 0.0001;
}

Sphere::Sphere(Vec3 center, double radius, Material material)
    : Shape(material), m_center(center), m_radius(radius) {}

std::optional<HitInfo> Sphere::Intersect(const Ray& ray) const {
    const Vec3 oc = ray.origin - m_center;
    const double a = Dot(ray.direction, ray.direction);
    const double b = 2.0 * Dot(oc, ray.direction);
    const double c = Dot(oc, oc) - m_radius * m_radius;
    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) return std::nullopt;

    const double root = std::sqrt(discriminant);
    const double nearT = (-b - root) / (2.0 * a);
    const double farT = (-b + root) / (2.0 * a);
    const double t = nearT > kEpsilon ? nearT : farT;
    if (t <= kEpsilon) return std::nullopt;

    const Vec3 point = ray.origin + ray.direction * t;
    return HitInfo{t, point, Normalize(point - m_center), m_material};
}

Plane::Plane(Vec3 point, Vec3 normal, Material material)
    : Shape(material), m_point(point), m_normal(Normalize(normal)) {}

std::optional<HitInfo> Plane::Intersect(const Ray& ray) const {
    const double denominator = Dot(ray.direction, m_normal);
    if (std::abs(denominator) < kEpsilon) return std::nullopt;

    const double t = Dot(m_point - ray.origin, m_normal) / denominator;
    if (t <= kEpsilon) return std::nullopt;

    HitInfo hit{t, ray.origin + ray.direction * t, m_normal, m_material};
    const int checker = (static_cast<int>(std::floor(hit.point.x)) + static_cast<int>(std::floor(hit.point.z))) & 1;
    hit.material.albedo = checker == 0 ? m_material.albedo : m_material.albedo * 0.55;
    return hit;
}

Scene::Scene() {
    m_shapes.emplace_back(std::make_unique<Sphere>(Vec3(-1.15, -0.2, -2.6), 0.85, Material{Vec3(0.95, 0.22, 0.16), 0.55, 72.0, 0.22}));
    m_shapes.emplace_back(std::make_unique<Sphere>(Vec3(0.9, 0.0, -3.3), 0.7, Material{Vec3(0.15, 0.55, 1.0), 0.8, 96.0, 0.38}));
    m_shapes.emplace_back(std::make_unique<Sphere>(Vec3(0.05, -0.85, -1.7), 0.42, Material{Vec3(1.0, 0.78, 0.18), 0.4, 40.0, 0.12}));
    m_shapes.emplace_back(std::make_unique<Plane>(Vec3(0.0, -1.28, 0.0), Vec3(0.0, 1.0, 0.0), Material{Vec3(0.7, 0.74, 0.82), 0.2, 24.0, 0.08}));

    m_lights.push_back({Vec3(-3.2, 4.8, 0.4), Vec3(1.0, 0.92, 0.78), 1.8});
    m_lights.push_back({Vec3(2.7, 2.2, 1.2), Vec3(0.48, 0.65, 1.0), 0.65});
}

std::optional<HitInfo> Scene::ClosestHit(const Ray& ray) const {
    std::optional<HitInfo> closest;
    double closestT = std::numeric_limits<double>::max();
    for (const auto& shape : m_shapes) {
        const auto hit = shape->Intersect(ray);
        if (hit && hit->t < closestT) {
            closestT = hit->t;
            closest = hit;
        }
    }
    return closest;
}

bool Scene::IsOccluded(const Ray& ray, double maxDistance) const {
    for (const auto& shape : m_shapes) {
        const auto hit = shape->Intersect(ray);
        if (hit && hit->t < maxDistance) return true;
    }
    return false;
}
