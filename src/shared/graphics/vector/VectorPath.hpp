#pragma once

#include <cstdint>
#include <cstddef>

#include "../DisplayPort.hpp"

namespace tupos {

struct VectorPoint {

    float x;
    float y;
};

enum class PathOp : uint8_t {

    MoveTo,
    LineTo,
    QuadraticTo,
    Close
};

struct PathCommand {

    PathOp op;

    VectorPoint a;
    VectorPoint b;

    static constexpr PathCommand M(
        float x,
        float y
    ) {

        return {
            PathOp::MoveTo,
            {x, y},
            {0, 0}
        };
    }

    static constexpr PathCommand L(
        float x,
        float y
    ) {

        return {
            PathOp::LineTo,
            {x, y},
            {0, 0}
        };
    }

    static constexpr PathCommand Q(
        float cx, float cy,
        float x, float y
    ) {

        return {
            PathOp::QuadraticTo,
            {cx, cy},
            {x, y}
        };
    }

    static constexpr PathCommand Z() {

        return {
            PathOp::Close,
            {0, 0},
            {0, 0}
        };
    }
};

struct VectorPath {

    const PathCommand* commands;

    std::size_t count;
};

struct PathStyle {

    bool fill;
    Color fillColor;

    bool stroke;
    Color strokeColor;
};

struct PathTransform {

    float scaleX;
    float scaleY;

    float translateX;
    float translateY;

    float crossX;
    float crossY;

    VectorPoint apply(VectorPoint point) const {

        return {

            point.x * scaleX +
            point.y * crossX +
            translateX,

            point.x * crossY +
            point.y * scaleY +
            translateY
        };
    }
};

}