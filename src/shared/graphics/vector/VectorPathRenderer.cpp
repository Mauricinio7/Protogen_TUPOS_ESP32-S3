#include "VectorPathRenderer.hpp"

#include <algorithm>
#include <cmath>

namespace tupos {

VectorPathRenderer::VectorPathRenderer(
    Renderer2D& renderer,
    int width,
    int height
)
    : renderer_(renderer),
      width_(width),
      height_(height) {}

bool VectorPathRenderer::validPoint(
    VectorPoint point
) const {

    return std::isfinite(point.x) &&
           std::isfinite(point.y) &&
           std::abs(point.x) <= 512.0f &&
           std::abs(point.y) <= 512.0f;
}

bool VectorPathRenderer::addEdge(
    VectorPoint start,
    VectorPoint end
) {

    if (!validPoint(start) || !validPoint(end)) {
        return false;
    }

    if (start.x == end.x && start.y == end.y) {
        return true;
    }

    if (edgeCount_ >= MAX_EDGES) {
        return false;
    }

    edges_[edgeCount_++] = {start, end};

    return true;
}

bool VectorPathRenderer::flatten(
    const VectorPath& path,
    const PathTransform& transform,
    bool requireClosed
) {

    edgeCount_ = 0;

    if (path.commands == nullptr ||
        path.count == 0 ||
        path.count > MAX_COMMANDS) {

        return false;
    }

    VectorPoint current = {0, 0};
    VectorPoint start = {0, 0};

    bool open = false;

    for (std::size_t i = 0; i < path.count; ++i) {

        const PathCommand& command =
            path.commands[i];

        switch (command.op) {

            case PathOp::MoveTo: {

                if (requireClosed && open) {
                    return false;
                }

                current = transform.apply(command.a);

                if (!validPoint(current)) {
                    return false;
                }

                start = current;
                open = true;

                break;
            }

            case PathOp::LineTo: {

                if (!open) {
                    return false;
                }

                const VectorPoint end =
                    transform.apply(command.a);

                if (!addEdge(current, end)) {
                    return false;
                }

                current = end;

                break;
            }

            case PathOp::QuadraticTo: {

                if (!open) {
                    return false;
                }

                const VectorPoint control =
                    transform.apply(command.a);

                const VectorPoint end =
                    transform.apply(command.b);

                if (!validPoint(control) ||
                    !validPoint(end)) {

                    return false;
                }

                constexpr int SEGMENTS = 16;

                VectorPoint previous = current;

                for (int j = 1; j <= SEGMENTS; ++j) {

                    const float t =
                        static_cast<float>(j) / SEGMENTS;

                    const float u = 1.0f - t;

                    const VectorPoint next = {

                        u * u * current.x +
                        2.0f * u * t * control.x +
                        t * t * end.x,

                        u * u * current.y +
                        2.0f * u * t * control.y +
                        t * t * end.y
                    };

                    if (!addEdge(previous, next)) {
                        return false;
                    }

                    previous = next;
                }

                current = end;

                break;
            }

            case PathOp::Close: {

                if (!open) {
                    return false;
                }

                if (!addEdge(current, start)) {
                    return false;
                }

                current = start;
                open = false;

                break;
            }

            default:
                return false;
        }
    }

    if (requireClosed && open) {
        return false;
    }

    return true;
}

void VectorPathRenderer::fill(Color color) {

    for (int y = 0; y < height_; ++y) {

        const float scanY = y + 0.5f;

        std::size_t count = 0;

        for (std::size_t i = 0;
             i < edgeCount_;
             ++i) {

            const Edge& edge = edges_[i];

            const VectorPoint& a = edge.start;
            const VectorPoint& b = edge.end;

            // Ignorar aristas horizontales.

            if (a.y == b.y) {
                continue;
            }

            const bool crosses =

                (a.y <= scanY && b.y > scanY) ||

                (b.y <= scanY && a.y > scanY);

            if (!crosses) {
                continue;
            }

            const float t =
                (scanY - a.y) / (b.y - a.y);

            const float x =
                a.x + t * (b.x - a.x);

            intersections_[count++] = x;
        }

        std::sort(
            intersections_.begin(),
            intersections_.begin() + count
        );

        for (std::size_t i = 0;
             i + 1 < count;
             i += 2) {

            int startX = std::ceil(
                intersections_[i] - 0.5f
            );

            int endX = std::ceil(
                intersections_[i + 1] - 0.5f
            ) - 1;

            if (startX < 0) {
                startX = 0;
            }

            if (endX >= width_) {
                endX = width_ - 1;
            }

            if (endX >= startX) {

                renderer_.fillRect(
                    startX,
                    y,
                    endX - startX + 1,
                    1,
                    color
                );
            }
        }
    }
}

void VectorPathRenderer::stroke(Color color) {

    for (std::size_t i = 0;
         i < edgeCount_;
         ++i) {

        const Edge& edge = edges_[i];

        renderer_.drawLine(
            {
                static_cast<int>(
                    std::lround(edge.start.x)
                ),
                static_cast<int>(
                    std::lround(edge.start.y)
                )
            },
            {
                static_cast<int>(
                    std::lround(edge.end.x)
                ),
                static_cast<int>(
                    std::lround(edge.end.y)
                )
            },
            color
        );
    }
}

bool VectorPathRenderer::draw(
    const VectorPath& path,
    const PathStyle& style,
    PathTransform transform
) {

    if (width_ <= 0 || height_ <= 0) {
        return false;
    }

    if (!flatten(path, transform, style.fill)) {
        return false;
    }

    if (style.fill) {

        fill(style.fillColor);
    }

    if (style.stroke) {

        stroke(style.strokeColor);
    }

    return true;
}

}