
#include "Hub75Display.h"
#include "../config/HardwareConfig.h"

namespace tupos {

bool Hub75Display::begin() {

    HUB75_I2S_CFG::i2s_pins pins = {

        hardware::R1,
        hardware::G1,
        hardware::B1,

        hardware::R2,
        hardware::G2,
        hardware::B2,

        hardware::A,
        hardware::B,
        hardware::C,
        hardware::D,
        hardware::E,

        hardware::LAT,
        hardware::OE,
        hardware::CLK
    };

    HUB75_I2S_CFG config(
        hardware::PANEL_WIDTH,
        hardware::PANEL_HEIGHT,
        hardware::PANEL_CHAIN,
        pins
    );

    // Configuracion comprobada en Arduino IDE.
    config.i2sspeed = HUB75_I2S_CFG::HZ_20M;
    config.double_buff = false;

    panel_ = new MatrixPanel_I2S_DMA(config);

    if (!panel_->begin()) {
        return false;
    }

    setBrightness(
        hardware::DEFAULT_BRIGHTNESS
    );

    clear();

    return true;
}

void Hub75Display::setBrightness(
    uint8_t brightness
) {
    panel_->setBrightness8(brightness);
}

int Hub75Display::width() const {
    return hardware::DISPLAY_WIDTH;
}

int Hub75Display::height() const {
    return hardware::DISPLAY_HEIGHT;
}

void Hub75Display::clear() {
    panel_->clearScreen();
}

void Hub75Display::drawPixel(
    int x,
    int y,
    Color color
) {
    panel_->drawPixel(x, y, color);
}

void Hub75Display::fillRect(
    int x,
    int y,
    int width,
    int height,
    Color color
) {
    panel_->fillRect(
        x, y, width, height, color
    );
}

}
