#pragma once

#include <cstddef>
#include "DisplayPort.hpp"

namespace tupos {

struct Point {
    int x;
    int y;
};

class Renderer2D final {
public:
    explicit Renderer2D(DisplayPort& target);

    void clear();

    void drawPixel(int x, int y, Color color);

    void drawLine(
        Point start,
        Point end,
        Color color
    );

    void drawRect(
        int x, int y,
        int width, int height,
        Color color
    );

    void fillRect(
        int x, int y,
        int width, int height,
        Color color
    );

    void drawCircle(
        Point center,
        int radius,
        Color color
    );

    void fillCircle(
        Point center,
        int radius,
        Color color
    );

    void drawEllipse(
        Point center,
        int radiusX,
        int radiusY,
        Color color
    );

    void fillEllipse(
        Point center,
        int radiusX,
        int radiusY,
        Color color
    );

    void drawPolygon(
        const Point* points,
        std::size_t count,
        Color color
    );

    void drawQuadraticBezier(
        Point start,
        Point control,
        Point end,
        Color color,
        int segments = 24
    );

private:
    DisplayPort& target_;
};

}