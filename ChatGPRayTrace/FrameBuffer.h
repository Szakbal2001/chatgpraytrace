#pragma once

#include "Vec3.h"
#include <cstdint>
#include <memory>
#include <vector>

struct HDC__;
typedef HDC__* HDC;
struct tagRECT;
typedef tagRECT RECT;
struct BitmapInfoHolder;

class FrameBuffer {
public:
    FrameBuffer(int width, int height);
    ~FrameBuffer();
    void Resize(int width, int height);
    void SetPixel(int x, int y, const Vec3& color);
    void Present(HDC targetDc, const RECT& clientRect) const;
    [[nodiscard]] int Width() const { return m_width; }
    [[nodiscard]] int Height() const { return m_height; }
    [[nodiscard]] std::uint32_t* Pixels() { return m_pixels.data(); }

private:
    int m_width;
    int m_height;
    std::unique_ptr<BitmapInfoHolder> m_bitmapInfo;
    std::vector<std::uint32_t> m_pixels;
};
