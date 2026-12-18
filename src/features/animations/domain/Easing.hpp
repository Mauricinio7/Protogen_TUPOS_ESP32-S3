#pragma once

namespace tupos {

enum class Easing {
    Linear,
    EaseInCubic,
    EaseOutCubic,
    EaseInOutCubic
};

inline float applyEasing(Easing easing, float t) {

    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    switch (easing) {

        case Easing::Linear:
            return t;

        case Easing::EaseInCubic:
            return t * t * t;

        case Easing::EaseOutCubic: {
            const float u = 1.0f - t;
            return 1.0f - u * u * u;
        }

        case Easing::EaseInOutCubic: {

            if (t < 0.5f) {
                return 4.0f * t * t * t;
            }

            const float u = 2.0f - 2.0f * t;

            return 1.0f - (u * u * u) / 2.0f;
        }

        default:
            return t;
    }
}

}