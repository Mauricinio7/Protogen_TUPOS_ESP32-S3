#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "Keyframe.hpp"
#include "Easing.hpp"

namespace tupos {

enum class AnimationProperty {

    TranslateX,
    TranslateY,

    ScaleX,
    ScaleY,

    Rotation,

    ColorRed,
    ColorGreen,
    ColorBlue
};

class AnimationTrack final {
public:

    static constexpr std::size_t MAX_KEYFRAMES = 32;

    AnimationTrack(
        uint8_t targetLayer = 0,
        AnimationProperty property =
            AnimationProperty::ScaleY
    );

    bool addKeyframe(
        uint32_t timeMs,
        float value
    );

    float sample(uint32_t timeMs) const;

    void setEasing(Easing easing);

    void clear();

    uint8_t targetLayer() const;

    AnimationProperty property() const;

    std::size_t keyframeCount() const;

    uint32_t duration() const;

private:

    uint8_t targetLayer_;

    AnimationProperty property_;

    Easing easing_ = Easing::Linear;

    std::array<Keyframe, MAX_KEYFRAMES> keyframes_{};

    std::size_t count_ = 0;
};

}