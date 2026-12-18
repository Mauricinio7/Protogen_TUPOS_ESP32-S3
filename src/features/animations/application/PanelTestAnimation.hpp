
#pragma once

#include <stdint.h>

#include "../../../shared/graphics/DisplayPort.hpp"

namespace tupos {

class PanelTestAnimation {

public:

    explicit PanelTestAnimation(
        DisplayPort& display
    );

    void start(uint32_t now);

    void update(uint32_t now);

private:

    DisplayPort& display_;

    uint32_t startedAt_ = 0;

    int lastPhase_ = -1;
    int lastX_ = -1;

};

}
