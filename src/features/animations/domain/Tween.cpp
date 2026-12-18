#include "Tween.hpp"

namespace tupos {

void Tween::start(
    float from,
    float to,
    uint32_t duration,
    uint32_t now,
    Easing easing,
    Playback playback
) {
    from_ = from;
    to_ = to;

    duration_ = duration;
    startedAt_ = now;

    easing_ = easing;
    playback_ = playback;
}

float Tween::valueAt(uint32_t now) const {

    if (duration_ == 0) {
        return to_;
    }

    const uint32_t elapsed = now - startedAt_;

    if (playback_ == Playback::Once &&
        elapsed >= duration_) {

        return to_;
    }

    const uint32_t cycle = elapsed / duration_;

    const uint32_t cycleTime = elapsed % duration_;

    float progress =
        static_cast<float>(cycleTime) /
        static_cast<float>(duration_);

    if (playback_ == Playback::PingPong) {

        if (cycle % 2 != 0) {
            progress = 1.0f - progress;
        }
    }

    const float easedProgress =
        applyEasing(easing_, progress);

    return from_ +
        (to_ - from_) * easedProgress;
}

bool Tween::isFinished(uint32_t now) const {

    if (duration_ == 0) {
        return true;
    }

    if (playback_ != Playback::Once) {
        return false;
    }

    return now - startedAt_ >= duration_;
}

void Tween::retarget(
    float to,
    uint32_t duration,
    uint32_t now,
    Easing easing
) {
    const float currentValue = valueAt(now);

    start(
        currentValue,
        to,
        duration,
        now,
        easing,
        Playback::Once
    );
}

}