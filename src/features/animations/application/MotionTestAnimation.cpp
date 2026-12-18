#include "MotionTestAnimation.hpp"

#include <cmath>

namespace tupos {

MotionTestAnimation::MotionTestAnimation(
    Renderer2D& renderer
) : renderer_(renderer) {}

void MotionTestAnimation::start(uint32_t now) {

    startedAt_ = now;

    gaze_.start(
        -5.0f,
        5.0f,
        1200,
        now,
        Easing::EaseInOutCubic,
        Playback::PingPong
    );

    mouth_.start(
        22.0f,
        35.0f,
        1800,
        now,
        Easing::EaseInOutCubic,
        Playback::PingPong
    );
}

float MotionTestAnimation::blinkAt(
    uint32_t now
) const {

    const uint32_t phase =
        (now - startedAt_) % 3200;

    // Ojo abierto

    if (phase < 2800) {
        return 1.0f;
    }

    // Cerrando el ojo

    if (phase < 2920) {

        const float progress =
            (phase - 2800) / 120.0f;

        return 1.0f - applyEasing(
            Easing::EaseInOutCubic,
            progress
        );
    }

    // Ojo cerrado

    if (phase < 3000) {
        return 0.0f;
    }

    // Abriendo el ojo

    const float progress =
        (phase - 3000) / 200.0f;

    return applyEasing(
        Easing::EaseInOutCubic,
        progress
    );
}

void MotionTestAnimation::drawSide(
    bool mirrored,
    int gaze,
    int eyeRadiusY,
    int mouthControlY
) {

    const Color cyan = rgb(0, 255, 255);
    const Color black = rgb(0, 0, 0);
    const Color white = rgb(255, 255, 255);

    // Coordenadas en espejo para ambos lados.

    const auto point = [mirrored](int x, int y) -> Point {

        return {
            mirrored ? 127 - x : x,
            y
        };
    };

    // Ojo

    if (eyeRadiusY <= 1) {

        renderer_.drawLine(
            point(10, 12),
            point(38, 12),
            cyan
        );

    } else {

        renderer_.fillEllipse(
            point(24, 12),
            14,
            eyeRadiusY,
            cyan
        );

        // Pupila

        if (eyeRadiusY > 3) {

            renderer_.fillEllipse(
                point(24 + gaze, 12),
                4,
                eyeRadiusY - 2,
                black
            );

            if (eyeRadiusY > 6) {

                renderer_.fillCircle(
                    point(23 + gaze, 9),
                    1,
                    white
                );
            }
        }
    }

    // Nariz

    const Point nose[] = {
        point(54, 8),
        point(60, 8),
        point(57, 12)
    };

    renderer_.drawPolygon(
        nose,
        3,
        cyan
    );

    // Boca

    renderer_.drawQuadraticBezier(
        point(8, 23),
        point(30, mouthControlY),
        point(59, 23),
        cyan
    );
}

void MotionTestAnimation::update(uint32_t now) {

    renderer_.clear();

    const int gaze = std::lround(
        gaze_.valueAt(now)
    );

    const int mouthControlY = std::lround(
        mouth_.valueAt(now)
    );

    const int eyeRadiusY = std::lround(
        9.0f * blinkAt(now)
    );

    drawSide(
        false,
        gaze,
        eyeRadiusY,
        mouthControlY
    );

    drawSide(
        true,
        gaze,
        eyeRadiusY,
        mouthControlY
    );
}

}