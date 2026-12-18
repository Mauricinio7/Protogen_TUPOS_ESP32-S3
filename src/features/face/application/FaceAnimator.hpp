#pragma once

#include <cstdint>

#include "../domain/FaceState.hpp"
#include "../../animations/domain/Tween.hpp"

namespace tupos {

class FaceAnimator final {
public:

    void start(uint32_t now);

    void setExpression(
        FaceExpression expression,
        uint32_t now,
        uint32_t duration = 350
    );

    void lookAt(
        float position,
        uint32_t now,
        uint32_t duration = 300
    );

    FaceState sample(uint32_t now) const;

private:

    Tween eyeOpen_;
    Tween browTilt_;

    Tween mouthControlY_;
    Tween mouthOpening_;
    Tween mouthHalfWidth_;

    Tween gaze_;

    uint32_t startedAt_ = 0;

    float blinkAt(uint32_t now) const;
};

}