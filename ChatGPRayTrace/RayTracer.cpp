#include "RayTracer.h"

#include <algorithm>
#include <thread>
#include <vector>

namespace {
constexpr int kMaxReflectionDepth = 3;
constexpr double kEpsilon = 0.0001;
}

RayTracer::RayTracer() = default;

void RayTracer::Render(const Camera& camera, FrameBuffer& frameBuffer) {
    const int width = frameBuffer.Width();
    const int height = frameBuffer.Height();
    const unsigned int hardwareThreads = std::max(1u, std::thread::hardware_concurrency());
    m_lastThreadCount = static_cast<int>(std::min<unsigned int>(hardwareThreads, static_cast<unsigned int>(height)));

    std::atomic<int> nextRow = 0;
    std::vector<std::thread> workers;
    workers.reserve(static_cast<size_t>(m_lastThreadCount));

    for (int threadIndex = 0; threadIndex < m_lastThreadCount; ++threadIndex) {
        workers.emplace_back([&, width, height]() {
            for (;;) {
                const int y = nextRow.fetch_add(1);
                if (y >= height) break;
                for (int x = 0; x < width; ++x) {
                    frameBuffer.SetPixel(x, y, TraceRay(camera.MakeRay(x, y, width, height), kMaxReflectionDepth));
                }
            }
        });
    }

    for (auto& worker : workers) {
        worker.join();
    }
}

Vec3 RayTracer::TraceRay(const Ray& ray, int depth) const {
    const auto hit = m_scene.ClosestHit(ray);
    if (!hit) return SkyColor(ray);
    return Shade(ray, *hit, depth);
}

Vec3 RayTracer::Shade(const Ray& ray, const HitInfo& hit, int depth) const {
    Vec3 color = hit.material.albedo * 0.06;
    const Vec3 viewDirection = -ray.direction;

    for (const Light& light : m_scene.Lights()) {
        const Vec3 toLight = light.position - hit.point;
        const double lightDistance = Length(toLight);
        const Vec3 lightDirection = Normalize(toLight);
        const Ray shadowRay{hit.point + hit.normal * kEpsilon, lightDirection};
        if (m_scene.IsOccluded(shadowRay, lightDistance)) continue;

        const double lambert = std::max(0.0, Dot(hit.normal, lightDirection));
        const Vec3 reflectedLight = Reflect(-lightDirection, hit.normal);
        const double phong = std::pow(std::max(0.0, Dot(viewDirection, reflectedLight)), hit.material.shininess) * hit.material.specular;
        const double attenuation = light.intensity / (1.0 + 0.045 * lightDistance * lightDistance);

        color += (hit.material.albedo * lambert + Vec3(phong, phong, phong)) * light.color * attenuation;
    }

    if (depth > 0 && hit.material.reflection > 0.0) {
        const Ray reflectionRay{hit.point + hit.normal * kEpsilon, Normalize(Reflect(ray.direction, hit.normal))};
        const Vec3 reflected = TraceRay(reflectionRay, depth - 1);
        color = color * (1.0 - hit.material.reflection) + reflected * hit.material.reflection;
    }

    return color;
}

Vec3 RayTracer::SkyColor(const Ray& ray) const {
    const double t = 0.5 * (ray.direction.y + 1.0);
    return Vec3(0.04, 0.06, 0.10) * (1.0 - t) + Vec3(0.42, 0.62, 0.95) * t;
}
