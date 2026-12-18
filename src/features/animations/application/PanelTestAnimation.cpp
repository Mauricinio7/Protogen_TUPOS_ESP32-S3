
#include "PanelTestAnimation.hpp"

namespace tupos {

PanelTestAnimation::PanelTestAnimation(
    DisplayPort& display
) : display_(display) {}

void PanelTestAnimation::start(uint32_t now) {

    startedAt_ = now;
    lastPhase_ = -1;
    lastX_ = -1;

}

void PanelTestAnimation::update(uint32_t now) {

    uint32_t elapsed = now - startedAt_;

    int phase = (elapsed / 2000) % 3;

    int width = display_.width();
    int height = display_.height();

    int half = width / 2;

    // Dibujar solamente al cambiar de fase.
    if (phase != lastPhase_) {

        display_.clear();

        lastX_ = -1;
        lastPhase_ = phase;

        if (phase == 0) {

            display_.fillRect(
                0, 0, half, height,
                rgb(255, 0, 0)
            );

            display_.fillRect(
                half, 0, half, height,
                rgb(0, 0, 255)
            );

        } else if (phase == 1) {

            display_.fillRect(
                0, 0, half, height,
                rgb(0, 255, 0)
            );

            display_.fillRect(
                half, 0, half, height,
                rgb(255, 0, 0)
            );

        }
    }

    // Animacion entre ambas pantallas.
    if (phase == 2) {

        constexpr int SIZE = 4;

        uint32_t progress = elapsed % 2000;

        int x = progress * (width - SIZE)
                / 2000;

        int y = (height - SIZE) / 2;

        if (x == lastX_) {
            return;
        }

        if (lastX_ >= 0) {

            display_.fillRect(
                lastX_, y, SIZE, SIZE,
                rgb(0, 0, 0)
            );

        }

        display_.fillRect(
            x, y, SIZE, SIZE,
            rgb(0, 255, 255)
        );

        lastX_ = x;
    }

}

}
