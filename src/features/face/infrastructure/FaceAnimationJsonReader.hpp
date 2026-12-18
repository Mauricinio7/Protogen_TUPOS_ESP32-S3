#pragma once

#include <ArduinoJson.h>

#include "../domain/FaceDefinition.hpp"

namespace tupos {

class FaceAnimationJsonReader final {
public:

    static bool read(
        JsonObjectConst root,
        FaceDefinition& definition
    );

    static bool readId(
        const char* value,
        char* output,
        std::size_t capacity
    );
};

}