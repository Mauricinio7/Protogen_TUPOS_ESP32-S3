#pragma once

#include "../domain/FaceDefinition.hpp"

#include "../../animations/application/AnimationPlayer.hpp"

#include "../../../shared/graphics/Renderer2D.hpp"
#include "../../../shared/graphics/vector/VectorPathRenderer.hpp"

namespace tupos {

class VectorFaceRenderer final {
public:

    VectorFaceRenderer(
        Renderer2D& renderer,
        VectorPathRenderer& vectorRenderer,
        int canvasWidth
    );

    bool render(
        const FaceDefinition& definition,
        const AnimationPlayer& player,
        uint32_t now
    );

private:

    Renderer2D& renderer_;

    VectorPathRenderer& vectorRenderer_;

    int canvasWidth_;
};

}