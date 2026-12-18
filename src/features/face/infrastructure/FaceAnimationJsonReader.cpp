#include "FaceAnimationJsonReader.hpp"

#include <cstring>
#include <cmath>

namespace tupos {

namespace {

bool readProperty(
    const char* name,
    AnimationProperty& property
) {

    if (!name) return false;

    if (std::strcmp(name, "translateX") == 0)
        property = AnimationProperty::TranslateX;

    else if (std::strcmp(name, "translateY") == 0)
        property = AnimationProperty::TranslateY;

    else if (std::strcmp(name, "scaleX") == 0)
        property = AnimationProperty::ScaleX;

    else if (std::strcmp(name, "scaleY") == 0)
        property = AnimationProperty::ScaleY;

    else if (std::strcmp(name, "rotation") == 0)
        property = AnimationProperty::Rotation;

    else if (std::strcmp(name, "red") == 0)
        property = AnimationProperty::ColorRed;

    else if (std::strcmp(name, "green") == 0)
        property = AnimationProperty::ColorGreen;

    else if (std::strcmp(name, "blue") == 0)
        property = AnimationProperty::ColorBlue;

    else
        return false;

    return true;
}

bool readEasing(
    const char* name,
    Easing& easing
) {

    if (!name) return false;

    if (std::strcmp(name, "linear") == 0)
        easing = Easing::Linear;

    else if (std::strcmp(name, "easeInCubic") == 0)
        easing = Easing::EaseInCubic;

    else if (std::strcmp(name, "easeOutCubic") == 0)
        easing = Easing::EaseOutCubic;

    else if (std::strcmp(name, "easeInOutCubic") == 0)
        easing = Easing::EaseInOutCubic;

    else
        return false;

    return true;
}

bool readPlayback(
    const char* name,
    Playback& playback
) {

    if (!name) return false;

    if (std::strcmp(name, "once") == 0)
        playback = Playback::Once;

    else if (std::strcmp(name, "loop") == 0)
        playback = Playback::Loop;

    else if (std::strcmp(name, "pingpong") == 0)
        playback = Playback::PingPong;

    else
        return false;

    return true;
}

bool validValue(
    AnimationProperty property,
    float value
) {

    if (!std::isfinite(value)) {
        return false;
    }

    switch (property) {

        case AnimationProperty::ScaleX:
        case AnimationProperty::ScaleY:

            return value >= 0.0f &&
                   value <= 3.0f;

        case AnimationProperty::Rotation:

            return value >= -360.0f &&
                   value <= 360.0f;

        case AnimationProperty::ColorRed:
        case AnimationProperty::ColorGreen:
        case AnimationProperty::ColorBlue:

            return value >= 0.0f &&
                   value <= 255.0f;

        default:

            return value >= -128.0f &&
                   value <= 128.0f;
    }
}

bool readTrack(
    JsonObjectConst object,
    const FaceDefinition& definition,
    uint32_t duration,
    AnimationTrack& track
) {

    const char* target =
        object["target"].as<const char*>();

    if (!target) return false;

    int layer = -1;

    for (std::size_t i = 0;
         i < definition.layerCount;
         ++i) {

        if (std::strcmp(
            target,
            definition.layers[i].id
        ) == 0) {

            layer = static_cast<int>(i);
            break;
        }
    }

    if (layer < 0) return false;

    AnimationProperty property;

    if (!readProperty(
        object["property"].as<const char*>(),
        property
    )) {
        return false;
    }

    Easing easing;

    if (!readEasing(
        object["easing"] | "linear",
        easing
    )) {
        return false;
    }

    track = AnimationTrack(
        static_cast<uint8_t>(layer),
        property
    );

    track.setEasing(easing);

    JsonArrayConst keyframes =
        object["keyframes"].as<JsonArrayConst>();

    if (keyframes.size() == 0 ||
        keyframes.size() > AnimationTrack::MAX_KEYFRAMES) {

        return false;
    }

    for (JsonVariantConst item : keyframes) {

        JsonArrayConst key =
            item.as<JsonArrayConst>();

        if (key.size() != 2 ||
            !key[0].is<uint32_t>() ||
            !key[1].is<float>()) {

            return false;
        }

        const uint32_t time =
            key[0].as<uint32_t>();

        const float value =
            key[1].as<float>();

        if (time > duration ||
            !validValue(property, value)) {

            return false;
        }

        if (track.keyframeCount() == 0 &&
            time != 0) {

            return false;
        }

        if (!track.addKeyframe(time, value)) {

            return false;
        }
    }

    return true;
}

}

bool FaceAnimationJsonReader::readId(
    const char* value,
    char* output,
    std::size_t capacity
) {

    if (!value) return false;

    const std::size_t length =
        std::strlen(value);

    if (length == 0 || length >= capacity) {

        return false;
    }

    for (std::size_t i = 0; i < length; ++i) {

        const char c = value[i];

        const bool valid =

            (c >= 'a' && c <= 'z') ||

            (c >= 'A' && c <= 'Z') ||

            (c >= '0' && c <= '9') ||

            c == '_' || c == '-';

        if (!valid) return false;
    }

    std::memcpy(output, value, length + 1);

    return true;
}

bool FaceAnimationJsonReader::read(
    JsonObjectConst root,
    FaceDefinition& definition
) {

    definition.animationCount = 0;
    definition.defaultAnimationIndex = 0;

    JsonArrayConst animations =
        root["animations"].as<JsonArrayConst>();

    if (animations.isNull() ||
        animations.size() > FaceDefinition::MAX_ANIMATIONS) {

        return false;
    }

    for (JsonVariantConst item : animations) {

        JsonObjectConst object =
            item.as<JsonObjectConst>();

        AnimationClip& clip =
            definition.animations[
                definition.animationCount
            ];

        if (!readId(
            object["id"].as<const char*>(),
            clip.id,
            sizeof(clip.id)
        )) {
            return false;
        }

        for (std::size_t i = 0;
             i < definition.animationCount;
             ++i) {

            if (std::strcmp(
                clip.id,
                definition.animations[i].id
            ) == 0) {

                return false;
            }
        }

        if (!object["duration"].is<uint32_t>()) {
            return false;
        }

        clip.durationMs =
            object["duration"].as<uint32_t>();

        if (clip.durationMs == 0 ||
            clip.durationMs > 600000) {

            return false;
        }

        if (!readPlayback(
            object["playback"] | "loop",
            clip.playback
        )) {
            return false;
        }

        JsonArrayConst tracks =
            object["tracks"].as<JsonArrayConst>();

        if (tracks.size() == 0 ||
            tracks.size() > AnimationClip::MAX_TRACKS) {

            return false;
        }

        clip.trackCount = 0;

        for (JsonVariantConst trackItem : tracks) {

            AnimationTrack& track =
                clip.tracks[clip.trackCount];

            if (!readTrack(
                trackItem.as<JsonObjectConst>(),
                definition,
                clip.durationMs,
                track
            )) {

                return false;
            }

            // Evitar dos pistas que controlen
            // simultáneamente la misma propiedad.

            for (std::size_t i = 0;
                 i < clip.trackCount;
                 ++i) {

                if (
                    clip.tracks[i].targetLayer() ==
                    track.targetLayer() &&

                    clip.tracks[i].property() ==
                    track.property()
                ) {

                    return false;
                }
            }

            clip.trackCount++;
        }

        definition.animationCount++;
    }

    const char* defaultId =
        root["defaultAnimation"].as<const char*>();

    if (defaultId) {

        for (std::size_t i = 0;
             i < definition.animationCount;
             ++i) {

            if (std::strcmp(
                defaultId,
                definition.animations[i].id
            ) == 0) {

                definition.defaultAnimationIndex = i;

                return true;
            }
        }

        return false;
    }

    return true;
}

}