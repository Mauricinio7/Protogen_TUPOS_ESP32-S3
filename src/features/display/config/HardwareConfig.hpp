
#pragma once

namespace tupos {
namespace hardware {

    constexpr int R1 = 4;
    constexpr int G1 = 5;
    constexpr int B1 = 6;

    constexpr int R2 = 7;
    constexpr int G2 = 8;
    constexpr int B2 = 9;

    constexpr int A = 10;
    constexpr int B = 11;
    constexpr int C = 12;
    constexpr int D = 13;
    constexpr int E = -1;

    constexpr int CLK = 14;
    constexpr int LAT = 15;
    constexpr int OE = 16;

    constexpr int PANEL_WIDTH = 64;
    constexpr int PANEL_HEIGHT = 32;
    constexpr int PANEL_CHAIN = 2;

    constexpr int DISPLAY_WIDTH =
        PANEL_WIDTH * PANEL_CHAIN;

    constexpr int DISPLAY_HEIGHT =
        PANEL_HEIGHT;

    constexpr unsigned char DEFAULT_BRIGHTNESS = 40;

}
}
