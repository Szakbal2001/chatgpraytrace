#pragma once

#include "Vec3.h"

struct Ray {
    Vec3 origin;
    Vec3 direction;
};

class Camera {
public:
    Camera();
    void MoveForward(double amount);
    void MoveRight(double amount);
    [[nodiscard]] Ray MakeRay(int x, int y, int width, int height) const;
    [[nodiscard]] const Vec3& Position() const { return m_position; }

private:
    Vec3 m_position;
    Vec3 m_forward;
    Vec3 m_right;
    Vec3 m_up;
    double m_verticalFovRadians;
};
