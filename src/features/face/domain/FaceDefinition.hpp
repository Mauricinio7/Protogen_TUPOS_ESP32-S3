#pragma once

#include <array>
#include <cstddef>

#include "../../../shared/graphics/vector/VectorPath.hpp"
#include "../../animations/domain/AnimationClip.hpp"

namespace tupos {

enum class LayerMotion {

    None,
    Blink,
    Gaze,
    Mouth
};

struct FaceLayer {

    static constexpr std::size_t MAX_COMMANDS = 64;

    char id[24]{};

    LayerMotion motion = LayerMotion::None;

    VectorPoint anchor = {0.0f, 0.0f};

    PathStyle style = {
        false, 0,
        false, 0
    };

    std::array<PathCommand, MAX_COMMANDS> commands{};

    std::size_t commandCount = 0;

    VectorPath path() const {

        return {
            commands.data(),
            commandCount
        };
    }
};

struct FaceDefinition {

    static constexpr std::size_t MAX_LAYERS = 8;

    static constexpr std::size_t MAX_ANIMATIONS = 4;

    std::array<FaceLayer, MAX_LAYERS> layers{};

    std::size_t layerCount = 0;

    std::array<AnimationClip, MAX_ANIMATIONS> animations{};

    std::size_t animationCount = 0;

    std::size_t defaultAnimationIndex = 0;
};

}