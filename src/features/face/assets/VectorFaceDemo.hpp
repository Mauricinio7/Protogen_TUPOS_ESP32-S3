#pragma once

#include "../../../shared/graphics/vector/VectorPath.hpp"

namespace tupos {
namespace demo {

constexpr PathCommand EYE_COMMANDS[] = {

    PathCommand::M(10, 9),

    PathCommand::Q(22, -9, 40, 18),

    PathCommand::Q(22, 10, 10, 9),

    PathCommand::Z()
};

constexpr PathCommand MOUTH_COMMANDS[] = {

    PathCommand::M(8, 19),

    PathCommand::Q(15, 32, 30, 27),

    PathCommand::L(35, 24),

    PathCommand::L(39, 27),

    PathCommand::Q(50, 30, 58, 21)
};

constexpr PathCommand NOSE_COMMANDS[] = {

    PathCommand::M(53, 16),

    PathCommand::Q(54, 11, 58, 12)
};

constexpr VectorPath EYE = {

    EYE_COMMANDS,

    sizeof(EYE_COMMANDS) /
    sizeof(PathCommand)
};

constexpr VectorPath MOUTH = {

    MOUTH_COMMANDS,

    sizeof(MOUTH_COMMANDS) /
    sizeof(PathCommand)
};

constexpr VectorPath NOSE = {

    NOSE_COMMANDS,

    sizeof(NOSE_COMMANDS) /
    sizeof(PathCommand)
};

}
}