
#pragma once

#include <stdint.h>

namespace tupos {

using Color = uint16_t;

constexpr Color rgb(
    uint8_t r,
    uint8_t g,
    uint8_t b
) {
    return static_cast<Color>(
        ((r & 0xF8) << 8) |
        ((g & 0xFC) << 3) |
        (b >> 3)
    );
}

class DisplayPort {

public:

    virtual ~DisplayPort() = default;

    virtual int width() const = 0;
    virtual int height() const = 0;

    virtual void clear() = 0;

    virtual void drawPixel(
        int x,
        int y,
        Color color
    ) = 0;

    virtual void fillRect(
        int x,
        int y,
        int width,
        int height,
        Color color
    ) = 0;

};

}
