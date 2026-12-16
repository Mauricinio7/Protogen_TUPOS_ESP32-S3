
#include <Arduino.h>

#include "features/display/infrastructure/Hub75Display.h"

#include "features/animations/application/PanelTestAnimation.h"

using namespace tupos;

namespace {

    Hub75Display display;

    PanelTestAnimation animation(display);

}

void setup() {

    Serial.begin(115200);

    Serial.println("Tupos - Booting...");

    if (!display.begin()) {

        Serial.println(
            "ERROR: Display initialization"
        );

        while (true) {
            delay(1000);
        }
    }

    animation.start(millis());

    Serial.println("Tupos - Display OK");
    Serial.println("Tupos - System ready");

}

void loop() {

    animation.update(millis());

    delay(1);

}
