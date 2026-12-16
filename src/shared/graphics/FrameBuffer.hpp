#pragma once

#include <array>
#include <cstddef>
#include "DisplayPort.hpp"

namespace tupos {

template<int Width, int Height>
class FrameBuffer final : public DisplayPort {

public:

    static_assert(Width > 0 && Height > 0,
                  "Invalid framebuffer dimensions");

    int width() const override {
        return Width;
    }

    int height() const override {
        return Height;
    }

    void clear() override {
        pixels_.fill(0);
    }

    void drawPixel(
        int x,
        int y,
        Color color
    ) override {

        if (!isInside(x, y)) {
            return;
        }

        pixels_[y * Width + x] = color;
    }

    Color pixelAt(int x, int y) const {

        if (!isInside(x, y)) {
            return 0;
        }

        return pixels_[y * Width + x];
    }

    void fillRect(
        int x,
        int y,
        int w,
        int h,
        Color color
    ) override {

        if (w <= 0 || h <= 0) {
            return;
        }

        const int x0 = x < 0 ? 0 : x;
        const int y0 = y < 0 ? 0 : y;

        const int x1 =
            x + w > Width ? Width : x + w;

        const int y1 =
            y + h > Height ? Height : y + h;

        for (int py = y0; py < y1; ++py) {
            for (int px = x0; px < x1; ++px) {

                pixels_[py * Width + px] = color;

            }
        }
    }

private:

    std::array<
        Color,
        static_cast<std::size_t>(Width) * Height
    > pixels_{};

    bool isInside(int x, int y) const {

        return x >= 0 && x < Width &&
               y >= 0 && y < Height;
    }

};

}