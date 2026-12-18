#pragma once

#include "../domain/AnimationClip.hpp"

namespace tupos {

struct LayerPose {

    float translateX = 0.0f;
    float translateY = 0.0f;

    float scaleX = 1.0f;
    float scaleY = 1.0f;

    float rotation = 0.0f;

    float red = -1.0f;
    float green = -1.0f;
    float blue = -1.0f;
};

class AnimationPlayer final {
public:

    bool play(
        const AnimationClip& clip,
        uint32_t now
    );

    void stop();

    uint32_t positionAt(uint32_t now) const;

    LayerPose sample(
        std::size_t layer,
        uint32_t now
    ) const;

private:

    const AnimationClip* clip_ = nullptr;

    uint32_t startedAt_ = 0;
};

}