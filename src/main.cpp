#include <Arduino.h>
#include <LittleFS.h>

#include "features/display/config/HardwareConfig.hpp"
#include "features/display/infrastructure/Hub75Display.hpp"
#include "features/display/application/FramePresenter.hpp"

#include "features/animations/application/AnimationPlayer.hpp"

#include "features/face/infrastructure/FaceJsonLoader.hpp"
#include "features/face/presentation/VectorFaceRenderer.hpp"

#include "shared/graphics/FrameBuffer.hpp"
#include "shared/graphics/Renderer2D.hpp"
#include "shared/graphics/vector/VectorPathRenderer.hpp"

using namespace tupos;

namespace {

    constexpr int WIDTH =
        hardware::DISPLAY_WIDTH;

    constexpr int HEIGHT =
        hardware::DISPLAY_HEIGHT;

    constexpr uint32_t FRAME_INTERVAL = 20;

    Hub75Display display;

    FrameBuffer<WIDTH, HEIGHT> frame;

    FramePresenter<WIDTH, HEIGHT> presenter(display);

    Renderer2D renderer(frame);

    VectorPathRenderer vectorRenderer(
        renderer,
        WIDTH,
        HEIGHT
    );

    FaceDefinition activeFace;

    FaceJsonLoader faceLoader;

    AnimationPlayer player;

    VectorFaceRenderer faceRenderer(
        renderer,
        vectorRenderer,
        WIDTH
    );

    uint32_t lastFrameAt = 0;

    void stopWithError(const char* message) {

        Serial.println(message);

        while (true) {
            delay(1000);
        }
    }

    void printAnimations() {

        Serial.println("------------------------");
        Serial.println("Available animations:");
        Serial.println("------------------------");

        for (std::size_t i = 0;
             i < activeFace.animationCount;
             ++i) {

            Serial.printf(
                "%u - %s\n",
                static_cast<unsigned>(i + 1),
                activeFace.animations[i].id
            );
        }
    }

    void handleSerial(uint32_t now) {

        while (Serial.available()) {

            const char command =
                Serial.read();

            if (command == 'h') {

                printAnimations();

                continue;
            }

            if (command == 's') {

                player.stop();

                Serial.println("Animation stopped");

                continue;
            }

            if (command < '1' || command > '4') {

                continue;
            }

            const std::size_t index =
                command - '1';

            if (index >= activeFace.animationCount) {

                Serial.println("Animation not found");

                continue;
            }

            if (!player.play(
                activeFace.animations[index],
                now
            )) {

                Serial.println("Unable to play animation");

                continue;
            }

            Serial.print("Playing: ");

            Serial.println(
                activeFace.animations[index].id
            );
        }
    }
}

void setup() {

    Serial.begin(115200);

    Serial.println("========================");
    Serial.println("TUPOS - Animation Engine");
    Serial.println("========================");

    // Inicializar almacenamiento.

    if (!LittleFS.begin(false)) {

        stopWithError(
            "LittleFS initialization failed"
        );
    }

    Serial.println("LittleFS: OK");


    if (!faceLoader.load(
        LittleFS,
        "/active-face.json",
        activeFace
    )) {

        stopWithError(faceLoader.error());
    }

    Serial.println("Face definition: OK");

    Serial.printf(
        "Loaded layers: %u\n",
        static_cast<unsigned>(
            activeFace.layerCount
        )
    );

    Serial.printf(
        "Loaded animations: %u\n",
        static_cast<unsigned>(
            activeFace.animationCount
        )
    );

    // Inicializar pantallas.

    if (!display.begin()) {

        stopWithError(
            "Display initialization failed"
        );
    }

    Serial.println("Display: OK");

    lastFrameAt = millis();

    // Reproducir la animación definida
    // como predeterminada en el JSON.

    if (activeFace.animationCount > 0) {

        if (!player.play(
            activeFace.animations[
                activeFace.defaultAnimationIndex
            ],
            lastFrameAt
        )) {

            stopWithError(
                "Default animation failed"
            );
        }
    }

    printAnimations();

    Serial.println("h - Show animations");
    Serial.println("s - Stop animation");
    Serial.println("System ready");

    if (faceRenderer.render(
        activeFace,
        player,
        lastFrameAt
    )) {

        presenter.present(frame);
    }
}

void loop() {

    const uint32_t now = millis();

    handleSerial(now);

    if (now - lastFrameAt >= FRAME_INTERVAL) {

        lastFrameAt = now;

        if (faceRenderer.render(
            activeFace,
            player,
            now
        )) {

            presenter.present(frame);
        }
    }

    delay(1);
}