#include "Renderer2D.hpp"

#include <cmath>
#include <cstdlib>

namespace tupos {

Renderer2D::Renderer2D(DisplayPort& target)
    : target_(target) {}


void Renderer2D::clear() {
    target_.clear();
}

void Renderer2D::drawPixel(
    int x,
    int y,
    Color color
) {
    target_.drawPixel(x, y, color);
}

void Renderer2D::drawLine(
    Point start,
    Point end,
    Color color
) {
    int x = start.x;
    int y = start.y;

    const int dx = std::abs(end.x - x);
    const int dy = -std::abs(end.y - y);

    const int sx = x < end.x ? 1 : -1;
    const int sy = y < end.y ? 1 : -1;

    int error = dx + dy;

    while (true) {

        target_.drawPixel(x, y, color);

        if (x == end.x && y == end.y) {
            break;
        }

        const int e2 = 2 * error;

        if (e2 >= dy) {
            error += dy;
            x += sx;
        }

        if (e2 <= dx) {
            error += dx;
            y += sy;
        }
    }
}

void Renderer2D::drawRect(
    int x, int y,
    int width, int height,
    Color color
) {
    if (width <= 0 || height <= 0) {
        return;
    }

    const int right = x + width - 1;
    const int bottom = y + height - 1;

    drawLine({x, y}, {right, y}, color);
    drawLine({right, y}, {right, bottom}, color);
    drawLine({right, bottom}, {x, bottom}, color);
    drawLine({x, bottom}, {x, y}, color);
}

void Renderer2D::fillRect(
    int x, int y,
    int width, int height,
    Color color
) {
    if (width <= 0 || height <= 0) {
        return;
    }

    target_.fillRect(
        x, y, width, height, color
    );
}

void Renderer2D::drawCircle(
    Point center,
    int radius,
    Color color
) {
    drawEllipse(center, radius, radius, color);
}

void Renderer2D::fillCircle(
    Point center,
    int radius,
    Color color
) {
    fillEllipse(center, radius, radius, color);
}

void Renderer2D::drawEllipse(
    Point center,
    int radiusX,
    int radiusY,
    Color color
) {
    if (radiusX < 0 || radiusY < 0) {
        return;
    }

    if (radiusX == 0 || radiusY == 0) {
        drawLine(
            {center.x - radiusX, center.y - radiusY},
            {center.x + radiusX, center.y + radiusY},
            color
        );
        return;
    }

    for (int y = -radiusY; y <= radiusY; ++y) {

        const float ratio =
            static_cast<float>(y) / radiusY;

        const int x = std::lround(
            radiusX * std::sqrt(1.0f - ratio * ratio)
        );

        target_.drawPixel(
            center.x - x, center.y + y, color
        );

        target_.drawPixel(
            center.x + x, center.y + y, color
        );
    }

    for (int x = -radiusX; x <= radiusX; ++x) {

        const float ratio =
            static_cast<float>(x) / radiusX;

        const int y = std::lround(
            radiusY * std::sqrt(1.0f - ratio * ratio)
        );

        target_.drawPixel(
            center.x + x, center.y - y, color
        );

        target_.drawPixel(
            center.x + x, center.y + y, color
        );
    }
}

void Renderer2D::fillEllipse(
    Point center,
    int radiusX,
    int radiusY,
    Color color
) {
    if (radiusX < 0 || radiusY < 0) {
        return;
    }

    if (radiusX == 0 || radiusY == 0) {
        drawLine(
            {center.x - radiusX, center.y - radiusY},
            {center.x + radiusX, center.y + radiusY},
            color
        );
        return;
    }

    for (int y = -radiusY; y <= radiusY; ++y) {

        const float ratio =
            static_cast<float>(y) / radiusY;

        const int x = static_cast<int>(
            radiusX * std::sqrt(1.0f - ratio * ratio)
        );

        target_.fillRect(
            center.x - x,
            center.y + y,
            2 * x + 1,
            1,
            color
        );
    }
}

void Renderer2D::drawPolygon(
    const Point* points,
    std::size_t count,
    Color color
) {
    if (points == nullptr || count < 2) {
        return;
    }

    for (std::size_t i = 0; i < count; ++i) {

        const std::size_t next = (i + 1) % count;

        drawLine(
            points[i],
            points[next],
            color
        );
    }
}

void Renderer2D::drawQuadraticBezier(
    Point start,
    Point control,
    Point end,
    Color color,
    int segments
) {
    if (segments <= 0) {
        return;
    }

    Point previous = start;

    for (int i = 1; i <= segments; ++i) {

        const float t =
            static_cast<float>(i) / segments;

        const float u = 1.0f - t;

        Point current {
            static_cast<int>(std::lround(
                u * u * start.x +
                2.0f * u * t * control.x +
                t * t * end.x
            )),

            static_cast<int>(std::lround(
                u * u * start.y +
                2.0f * u * t * control.y +
                t * t * end.y
            ))
        };

        drawLine(previous, current, color);

        previous = current;
    }
}

}