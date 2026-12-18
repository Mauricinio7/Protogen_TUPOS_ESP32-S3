#include "AnimationTrack.hpp"

#include <cmath>

namespace tupos {

AnimationTrack::AnimationTrack(
    uint8_t targetLayer,
    AnimationProperty property
)
    : targetLayer_(targetLayer),
      property_(property) {}

bool AnimationTrack::addKeyframe(
    uint32_t timeMs,
    float value
) {

    if (count_ >= MAX_KEYFRAMES ||
        !std::isfinite(value)) {

        return false;
    }

    if (count_ > 0 &&
        timeMs <= keyframes_[count_ - 1].timeMs) {

        return false;
    }

    keyframes_[count_++] = {
        timeMs,
        value
    };

    return true;
}

float AnimationTrack::sample(
    uint32_t timeMs
) const {

    if (count_ == 0) {
        return 0.0f;
    }

    if (timeMs <= keyframes_[0].timeMs) {

        return keyframes_[0].value;
    }

    if (timeMs >= keyframes_[count_ - 1].timeMs) {

        return keyframes_[count_ - 1].value;
    }

    for (std::size_t i = 0; i + 1 < count_; ++i) {

        const Keyframe& start =
            keyframes_[i];

        const Keyframe& end =
            keyframes_[i + 1];

        if (timeMs <= end.timeMs) {

            const float progress =

                static_cast<float>(
                    timeMs - start.timeMs
                ) /

                static_cast<float>(
                    end.timeMs - start.timeMs
                );

            const float eased =
                applyEasing(easing_, progress);

            return start.value +

                (end.value - start.value) * eased;
        }
    }

    return keyframes_[count_ - 1].value;
}

void AnimationTrack::setEasing(
    Easing easing
) {

    easing_ = easing;
}

void AnimationTrack::clear() {

    count_ = 0;
}

uint8_t AnimationTrack::targetLayer() const {

    return targetLayer_;
}

AnimationProperty AnimationTrack::property() const {

    return property_;
}

std::size_t AnimationTrack::keyframeCount() const {

    return count_;
}

uint32_t AnimationTrack::duration() const {

    if (count_ == 0) {
        return 0;
    }

    return keyframes_[count_ - 1].timeMs;
}

}