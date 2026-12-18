#pragma once

#include "../../../shared/graphics/FrameBuffer.hpp"

namespace tupos {

template<int Width, int Height>
class FramePresenter {

public:

    explicit FramePresenter(DisplayPort& display)
        : display_(display) {}

    bool present(
        const FrameBuffer<Width, Height>& frame
    ) {

        if (display_.width() != Width ||
            display_.height() != Height) {
            return false;
        }

        for (int y = 0; y < Height; ++y) {

            for (int x = 0; x < Width; ++x) {

                const Color current =
                    frame.pixelAt(x, y);

                const Color previous =
                    previousFrame_.pixelAt(x, y);

                if (firstFrame_ ||
                    current != previous) {

                    display_.drawPixel(
                        x, y, current
                    );

                    previousFrame_.drawPixel(
                        x, y, current
                    );
                }
            }
        }

        firstFrame_ = false;

        return true;
    }

private:

    DisplayPort& display_;

    FrameBuffer<Width, Height> previousFrame_;

    bool firstFrame_ = true;

};

}