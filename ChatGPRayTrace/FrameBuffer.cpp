#include "FrameBuffer.h"

#include <windows.h>

struct BitmapInfoHolder {
    BITMAPINFO info{};
};

FrameBuffer::FrameBuffer(int width, int height)
    : m_width(width), m_height(height), m_bitmapInfo(std::make_unique<BitmapInfoHolder>()), m_pixels(static_cast<size_t>(width * height)) {
    Resize(width, height);
}

FrameBuffer::~FrameBuffer() = default;

void FrameBuffer::Resize(int width, int height) {
    m_width = width;
    m_height = height;
    m_pixels.assign(static_cast<size_t>(m_width * m_height), 0);
    m_bitmapInfo->info = {};
    m_bitmapInfo->info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    m_bitmapInfo->info.bmiHeader.biWidth = m_width;
    m_bitmapInfo->info.bmiHeader.biHeight = -m_height;
    m_bitmapInfo->info.bmiHeader.biPlanes = 1;
    m_bitmapInfo->info.bmiHeader.biBitCount = 32;
    m_bitmapInfo->info.bmiHeader.biCompression = BI_RGB;
}

void FrameBuffer::SetPixel(int x, int y, const Vec3& color) {
    const Vec3 clamped = Clamp01(color);
    const auto r = static_cast<std::uint32_t>(std::pow(clamped.x, 1.0 / 2.2) * 255.0);
    const auto g = static_cast<std::uint32_t>(std::pow(clamped.y, 1.0 / 2.2) * 255.0);
    const auto b = static_cast<std::uint32_t>(std::pow(clamped.z, 1.0 / 2.2) * 255.0);
    m_pixels[static_cast<size_t>(y * m_width + x)] = (r << 16) | (g << 8) | b;
}

void FrameBuffer::Present(HDC targetDc, const RECT& clientRect) const {
    StretchDIBits(targetDc, 0, 0, clientRect.right - clientRect.left, clientRect.bottom - clientRect.top,
                  0, 0, m_width, m_height, m_pixels.data(), &m_bitmapInfo->info, DIB_RGB_COLORS, SRCCOPY);
}
