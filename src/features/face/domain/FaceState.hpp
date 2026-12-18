#pragma once

namespace tupos {

enum class FaceExpression {
    Neutral,
    Happy,
    Surprised,
    Angry,
    Sleeping
};

struct FaceState {

    float eyeOpen;
    float browTilt;

    float mouthControlY;
    float mouthOpening;
    float mouthHalfWidth;

    float gaze;
};

inline FaceState facePreset(FaceExpression expression) {

    switch (expression) {

        case FaceExpression::Happy:
            return {0.85f, -1.0f, 34.0f, 3.0f, 25.0f, 0.0f};

        case FaceExpression::Surprised:
            return {1.0f, 0.0f, 24.0f, 11.0f, 6.0f, 0.0f};

        case FaceExpression::Angry:
            return {0.75f, 4.0f, 15.0f, 0.0f, 23.0f, 0.0f};

        case FaceExpression::Sleeping:
            return {0.0f, 0.0f, 25.0f, 0.0f, 15.0f, 0.0f};

        case FaceExpression::Neutral:
        default:
            return {1.0f, 0.0f, 24.0f, 0.0f, 23.0f, 0.0f};
    }
}

}