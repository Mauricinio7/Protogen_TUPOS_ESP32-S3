#include "AnimationPlayer.hpp"

namespace tupos {

bool AnimationPlayer::play(
    const AnimationClip& clip,
    uint32_t now
) {

    if (clip.durationMs == 0 ||
        clip.trackCount > AnimationClip::MAX_TRACKS) {

        return false;
    }

    clip_ = &clip;

    startedAt_ = now;

    return true;
}

void AnimationPlayer::stop() {

    clip_ = nullptr;
}

uint32_t AnimationPlayer::positionAt(
    uint32_t now
) const {

    if (clip_ == nullptr) {
        return 0;
    }

    const uint32_t elapsed = now - startedAt_;

    const uint32_t duration = clip_->durationMs;

    switch (clip_->playback) {

        case Playback::Once:

            return elapsed >= duration
                ? duration
                : elapsed;

        case Playback::Loop:

            return elapsed % duration;

        case Playback::PingPong: {

            const uint32_t cycle =
                elapsed / duration;

            const uint32_t position =
                elapsed % duration;

            return cycle % 2 == 0
                ? position
                : duration - position;
        }
    }

    return 0;
}

LayerPose AnimationPlayer::sample(
    std::size_t layer,
    uint32_t now
) const {

    LayerPose pose;

    if (clip_ == nullptr) {
        return pose;
    }

    const uint32_t position = positionAt(now);

    for (std::size_t i = 0;
         i < clip_->trackCount;
         ++i) {

        const AnimationTrack& track =
            clip_->tracks[i];

        if (track.targetLayer() != layer) {
            continue;
        }

        const float value = track.sample(position);

        switch (track.property()) {

            case AnimationProperty::TranslateX:
                pose.translateX = value;
                break;

            case AnimationProperty::TranslateY:
                pose.translateY = value;
                break;

            case AnimationProperty::ScaleX:
                pose.scaleX = value;
                break;

            case AnimationProperty::ScaleY:
                pose.scaleY = value;
                break;

            case AnimationProperty::Rotation:
                pose.rotation = value;
                break;

            case AnimationProperty::ColorRed:
                pose.red = value;
                break;

            case AnimationProperty::ColorGreen:
                pose.green = value;
                break;

            case AnimationProperty::ColorBlue:
                pose.blue = value;
                break;
        }
    }

    return pose;
}

}