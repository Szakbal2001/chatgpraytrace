#include "Camera.h"

Camera::Camera()
    : m_position(0.0, 0.35, 3.8),
      m_forward(Normalize(Vec3(0.0, -0.08, -1.0))),
      m_right(1.0, 0.0, 0.0),
      m_up(Normalize(Cross(m_right, m_forward))),
      m_verticalFovRadians(60.0 * 3.14159265358979323846 / 180.0) {}

void Camera::MoveForward(double amount) {
    m_position += m_forward * amount;
}

void Camera::MoveRight(double amount) {
    m_position += m_right * amount;
}

Ray Camera::MakeRay(int x, int y, int width, int height) const {
    const double aspect = static_cast<double>(width) / static_cast<double>(height);
    const double scale = std::tan(m_verticalFovRadians * 0.5);
    const double px = (2.0 * ((static_cast<double>(x) + 0.5) / static_cast<double>(width)) - 1.0) * aspect * scale;
    const double py = (1.0 - 2.0 * ((static_cast<double>(y) + 0.5) / static_cast<double>(height))) * scale;
    return {m_position, Normalize(m_forward + m_right * px + m_up * py)};
}
