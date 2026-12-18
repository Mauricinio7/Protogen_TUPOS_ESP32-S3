
#pragma once

#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

#include "../../../shared/graphics/DisplayPort.hpp"

namespace tupos {

class Hub75Display final : public DisplayPort {

public:

    Hub75Display() = default;

    Hub75Display(const Hub75Display&) = delete;

    Hub75Display& operator=(
        const Hub75Display&
    ) = delete;

    bool begin();

    void setBrightness(uint8_t brightness);

    int width() const override;

    int height() const override;

    void clear() override;

    void drawPixel(
        int x,
        int y,
        Color color
    ) override;

    void fillRect(
        int x,
        int y,
        int width,
        int height,
        Color color
    ) override;

private:

    MatrixPanel_I2S_DMA* panel_ = nullptr;

};

}
