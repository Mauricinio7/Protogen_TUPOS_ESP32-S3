#include "FaceAnimator.hpp"

namespace tupos {

void FaceAnimator::start(uint32_t now) {

    startedAt_ = now;

    const FaceState initial =
        facePreset(FaceExpression::Neutral);

    eyeOpen_.start(
        initial.eyeOpen, initial.eyeOpen, 0, now
    );

    browTilt_.start(
        initial.browTilt, initial.browTilt, 0, now
    );

    mouthControlY_.start(
        initial.mouthControlY,
        initial.mouthControlY,
        0, now
    );

    mouthOpening_.start(
        initial.mouthOpening,
        initial.mouthOpening,
        0, now
    );

    mouthHalfWidth_.start(
        initial.mouthHalfWidth,
        initial.mouthHalfWidth,
        0, now
    );

    gaze_.start(
        -5.0f,
        5.0f,
        1500,
        now,
        Easing::EaseInOutCubic,
        Playback::PingPong
    );
}

void FaceAnimator::setExpression(
    FaceExpression expression,
    uint32_t now,
    uint32_t duration
) {

    const FaceState target =
        facePreset(expression);

    const Easing easing =
        Easing::EaseInOutCubic;

    eyeOpen_.retarget(
        target.eyeOpen, duration, now, easing
    );

    browTilt_.retarget(
        target.browTilt, duration, now, easing
    );

    mouthControlY_.retarget(
        target.mouthControlY, duration, now, easing
    );

    mouthOpening_.retarget(
        target.mouthOpening, duration, now, easing
    );

    mouthHalfWidth_.retarget(
        target.mouthHalfWidth, duration, now, easing
    );
}

void FaceAnimator::lookAt(
    float position,
    uint32_t now,
    uint32_t duration
) {

    if (position < -5.0f) position = -5.0f;
    if (position > 5.0f) position = 5.0f;

    gaze_.retarget(
        position, duration, now
    );
}

float FaceAnimator::blinkAt(uint32_t now) const {

    const uint32_t phase =
        (now - startedAt_) % 3200;

    // Ojo abierto

    if (phase < 2800) {
        return 1.0f;
    }

    // Cerrar

    if (phase < 2920) {

        const float t =
            (phase - 2800) / 120.0f;

        return 1.0f - applyEasing(
            Easing::EaseInOutCubic, t
        );
    }

    // Permanecer cerrado

    if (phase < 3000) {
        return 0.0f;
    }

    // Abrir

    const float t =
        (phase - 3000) / 200.0f;

    return applyEasing(
        Easing::EaseInOutCubic, t
    );
}

FaceState FaceAnimator::sample(
    uint32_t now
) const {

    return {
        eyeOpen_.valueAt(now) * blinkAt(now),
        browTilt_.valueAt(now),

        mouthControlY_.valueAt(now),
        mouthOpening_.valueAt(now),
        mouthHalfWidth_.valueAt(now),

        gaze_.valueAt(now)
    };
}

}