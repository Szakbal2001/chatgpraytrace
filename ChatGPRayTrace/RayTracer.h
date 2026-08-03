#pragma once

#include "Camera.h"
#include "FrameBuffer.h"
#include "Scene.h"
#include <atomic>

class RayTracer {
public:
    RayTracer();
    void Render(const Camera& camera, FrameBuffer& frameBuffer);
    [[nodiscard]] int LastThreadCount() const { return m_lastThreadCount; }

private:
    [[nodiscard]] Vec3 TraceRay(const Ray& ray, int depth) const;
    [[nodiscard]] Vec3 Shade(const Ray& ray, const HitInfo& hit, int depth) const;
    [[nodiscard]] Vec3 SkyColor(const Ray& ray) const;

    Scene m_scene;
    int m_lastThreadCount = 1;
};
