#pragma once

#include <array>

#include "VectorPath.hpp"
#include "../Renderer2D.hpp"

namespace tupos {

class VectorPathRenderer final {
public:

    VectorPathRenderer(
        Renderer2D& renderer,
        int width,
        int height
    );

    bool draw(
        const VectorPath& path,
        const PathStyle& style,
        PathTransform transform = {
            1.0f, 1.0f, 0.0f, 0.0f
        }
    );

private:

    struct Edge {

        VectorPoint start;
        VectorPoint end;
    };

    static constexpr std::size_t MAX_COMMANDS = 64;

    static constexpr std::size_t MAX_EDGES = 256;

    Renderer2D& renderer_;

    int width_;
    int height_;

    std::array<Edge, MAX_EDGES> edges_;

    std::array<float, MAX_EDGES> intersections_;

    std::size_t edgeCount_ = 0;

    bool addEdge(
        VectorPoint start,
        VectorPoint end
    );

    bool flatten(
        const VectorPath& path,
        const PathTransform& transform,
        bool requireClosed
    );

    void fill(Color color);

    void stroke(Color color);

    bool validPoint(VectorPoint point) const;
};

}