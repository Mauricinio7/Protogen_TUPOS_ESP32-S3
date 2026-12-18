#include "VectorFaceRenderer.hpp"

#include <cmath>

namespace tupos {

VectorFaceRenderer::VectorFaceRenderer(
    Renderer2D& renderer,
    VectorPathRenderer& vectorRenderer,
    int canvasWidth
)
    : renderer_(renderer),
      vectorRenderer_(vectorRenderer),
      canvasWidth_(canvasWidth) {}

bool VectorFaceRenderer::render(
    const FaceDefinition& definition,
    const AnimationPlayer& player,
    uint32_t now
) {

    renderer_.clear();

    for (int side = 0; side < 2; ++side) {

        const bool mirrored = side == 1;

        const float sign =
            mirrored ? -1.0f : 1.0f;

        for (std::size_t i = 0;
             i < definition.layerCount;
             ++i) {

            const FaceLayer& layer =
                definition.layers[i];

            const LayerPose pose =
                player.sample(i, now);

            // Conversión de grados a radianes.

            const float angle =
                pose.rotation * 0.01745329252f;

            const float cosine =
                std::cos(angle);

            const float sine =
                std::sin(angle);

            // Matriz de transformación afín.

            const float a =
                cosine * pose.scaleX;

            const float b =
                -sine * pose.scaleY;

            const float c =
                sine * pose.scaleX;

            const float d =
                cosine * pose.scaleY;

            // Transformación relativa al anclaje.

            const float tx =

                layer.anchor.x +
                pose.translateX -

                a * layer.anchor.x -
                b * layer.anchor.y;

            const float ty =

                layer.anchor.y +
                pose.translateY -

                c * layer.anchor.x -
                d * layer.anchor.y;

            // Reflejo del segundo panel.

            const float mirrorOffset =
                mirrored
                    ? canvasWidth_ - 1.0f
                    : 0.0f;

            const PathTransform transform = {

                sign * a,
                d,

                mirrorOffset + sign * tx,
                ty,

                sign * b,
                c
            };

            PathStyle style = layer.style;

            // Color dinámico de la capa.

            if (pose.red >= 0.0f ||
                pose.green >= 0.0f ||
                pose.blue >= 0.0f) {

                const Color base =
                    style.fill
                        ? style.fillColor
                        : style.strokeColor;

                int red =
                    ((base >> 11) & 31) * 255 / 31;

                int green =
                    ((base >> 5) & 63) * 255 / 63;

                int blue =
                    (base & 31) * 255 / 31;

                if (pose.red >= 0.0f) {

                    red = std::lround(pose.red);
                }

                if (pose.green >= 0.0f) {

                    green = std::lround(pose.green);
                }

                if (pose.blue >= 0.0f) {

                    blue = std::lround(pose.blue);
                }

                const Color animatedColor =
                    rgb(red, green, blue);

                style.fillColor =
                    animatedColor;

                style.strokeColor =
                    animatedColor;
            }


            if (!vectorRenderer_.draw(
                layer.path(),
                style,
                transform
            )) {

                return false;
            }
        }
    }

    return true;
}

}