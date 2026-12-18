#pragma once

#include <cstdint>

#include "../domain/Tween.hpp"

#include "../../../shared/graphics/Renderer2D.hpp"

namespace tupos {

class MotionTestAnimation final {
public:

    explicit MotionTestAnimation(
        Renderer2D& renderer
    );

    void start(uint32_t now);

    void update(uint32_t now);

private:

    Renderer2D& renderer_;

    Tween gaze_;
    Tween mouth_;

    uint32_t startedAt_ = 0;

    float blinkAt(uint32_t now) const;

    void drawSide(
        bool mirrored,
        int gaze,
        int eyeRadiusY,
        int mouthControlY
    );
};

}