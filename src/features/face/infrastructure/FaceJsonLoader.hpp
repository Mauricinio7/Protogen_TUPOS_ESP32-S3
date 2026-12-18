#pragma once

#include <FS.h>

#include "../domain/FaceDefinition.hpp"


namespace tupos {

class FaceJsonLoader final {
public:

    bool load(
        fs::FS& filesystem,
        const char* filename,
        FaceDefinition& output
    );

    const char* error() const;

private:

    FaceDefinition staging_;

    const char* error_ = "";

    bool fail(const char* message);
};

}