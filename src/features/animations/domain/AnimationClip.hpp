#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "AnimationTrack.hpp"
#include "Tween.hpp"

namespace tupos {

struct AnimationClip {

    static constexpr std::size_t MAX_TRACKS = 16;

    char id[24]{};

    uint32_t durationMs = 0;

    Playback playback = Playback::Loop;

    std::array<AnimationTrack, MAX_TRACKS> tracks{};

    std::size_t trackCount = 0;
};

}