#pragma once

#include <cstdint>
#include "Easing.hpp"

namespace tupos {

enum class Playback {
    Once,
    Loop,
    PingPong
};

class Tween final {
public:

    void start(
        float from,
        float to,
        uint32_t duration,
        uint32_t now,
        Easing easing = Easing::Linear,
        Playback playback = Playback::Once
    );

    float valueAt(uint32_t now) const;

    bool isFinished(uint32_t now) const;

    void retarget(
        float to,
        uint32_t duration,
        uint32_t now,
        Easing easing = Easing::EaseInOutCubic
    );

private:

    float from_ = 0.0f;
    float to_ = 0.0f;

    uint32_t duration_ = 0;
    uint32_t startedAt_ = 0;

    Easing easing_ = Easing::Linear;

    Playback playback_ = Playback::Once;
};

}