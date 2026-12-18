#include "FaceJsonLoader.hpp"
#include "FaceAnimationJsonReader.hpp"

#include <ArduinoJson.h>
#include <cmath>
#include <cstring>

namespace tupos {

namespace {

    constexpr std::size_t MAX_JSON_BYTES =
        24 * 1024;

    bool readNumber(
        JsonVariantConst value,
        float& result
    ) {

        if (!value.is<float>()) {
            return false;
        }

        result = value.as<float>();

        return std::isfinite(result) &&
               std::abs(result) <= 128.0f;
    }

    bool readColor(
        JsonArrayConst array,
        Color& color
    ) {

        if (array.size() != 3) {
            return false;
        }

        int values[3];

        for (int i = 0; i < 3; ++i) {

            if (!array[i].is<int>()) {
                return false;
            }

            values[i] = array[i].as<int>();

            if (values[i] < 0 ||
                values[i] > 255) {

                return false;
            }
        }

        color = rgb(
            values[0],
            values[1],
            values[2]
        );

        return true;
    }

    bool readMotion(
        const char* value,
        LayerMotion& motion
    ) {

        if (value == nullptr) {
            return false;
        }

        if (std::strcmp(value, "none") == 0) {

            motion = LayerMotion::None;
        }

        else if (std::strcmp(value, "blink") == 0) {

            motion = LayerMotion::Blink;
        }

        else if (std::strcmp(value, "gaze") == 0) {

            motion = LayerMotion::Gaze;
        }

        else if (std::strcmp(value, "mouth") == 0) {

            motion = LayerMotion::Mouth;
        }

        else {
            return false;
        }

        return true;
    }

    bool readPath(
        JsonArrayConst array,
        FaceLayer& layer
    ) {

        layer.commandCount = 0;

        if (array.size() == 0 ||
            array.size() > FaceLayer::MAX_COMMANDS) {

            return false;
        }

        bool open = false;

        std::size_t edgeBudget = 0;

        for (JsonVariantConst item : array) {

            JsonArrayConst row =
                item.as<JsonArrayConst>();

            const char* op =
                row[0].as<const char*>();

            if (op == nullptr) {
                return false;
            }

            PathCommand command;

            float x, y, cx, cy;

            if (std::strcmp(op, "M") == 0) {

                if (row.size() != 3 ||
                    !readNumber(row[1], x) ||
                    !readNumber(row[2], y)) {

                    return false;
                }

                if (layer.style.fill && open) {
                    return false;
                }

                command = PathCommand::M(x, y);

                open = true;
            }

            else if (std::strcmp(op, "L") == 0) {

                if (!open ||
                    row.size() != 3 ||
                    !readNumber(row[1], x) ||
                    !readNumber(row[2], y)) {

                    return false;
                }

                command = PathCommand::L(x, y);

                edgeBudget += 1;
            }

            else if (std::strcmp(op, "Q") == 0) {

                if (!open ||
                    row.size() != 5 ||
                    !readNumber(row[1], cx) ||
                    !readNumber(row[2], cy) ||
                    !readNumber(row[3], x) ||
                    !readNumber(row[4], y)) {

                    return false;
                }

                command = PathCommand::Q(
                    cx, cy, x, y
                );

                edgeBudget += 16;
            }

            else if (std::strcmp(op, "Z") == 0) {

                if (!open || row.size() != 1) {
                    return false;
                }

                command = PathCommand::Z();

                open = false;

                edgeBudget += 1;
            }

            else {
                return false;
            }

            if (edgeBudget > 256) {
                return false;
            }

            layer.commands[
                layer.commandCount++
            ] = command;
        }

        if (layer.style.fill && open) {
            return false;
        }

        return edgeBudget > 0;
    }

    bool readLayer(
        JsonObjectConst object,
        FaceLayer& layer
    ) {

        if (object.isNull()) {
            return false;
        }

        if (!FaceAnimationJsonReader::readId(
            object["id"].as<const char*>(),
            layer.id,
            sizeof(layer.id)
        )) {

            return false;
        }

        if (!readMotion(
            object["motion"] | "none",
            layer.motion
        )) {

            return false;
        }

        JsonArrayConst anchor =
            object["anchor"].as<JsonArrayConst>();

        if (anchor.size() != 2 ||
            !readNumber(anchor[0], layer.anchor.x) ||
            !readNumber(anchor[1], layer.anchor.y)) {

            return false;
        }

        if (!object["fill"].is<bool>() ||
            !object["stroke"].is<bool>()) {

            return false;
        }

        layer.style.fill =
            object["fill"].as<bool>();

        layer.style.stroke =
            object["stroke"].as<bool>();

        if (!layer.style.fill &&
            !layer.style.stroke) {

            return false;
        }

        Color color;

        if (!readColor(
            object["color"].as<JsonArrayConst>(),
            color
        )) {

            return false;
        }

        layer.style.fillColor = color;

        layer.style.strokeColor = color;

        return readPath(
            object["path"].as<JsonArrayConst>(),
            layer
        );
    }

}

bool FaceJsonLoader::fail(
    const char* message
) {

    error_ = message;

    return false;
}

const char* FaceJsonLoader::error() const {

    return error_;
}

bool FaceJsonLoader::load(
    fs::FS& filesystem,
    const char* filename,
    FaceDefinition& output
) {

    error_ = "";

    fs::File file =
        filesystem.open(filename, "r");

    if (!file) {

        return fail("Unable to open face file");
    }

    if (file.size() == 0 ||
        file.size() > MAX_JSON_BYTES) {

        file.close();

        return fail("Invalid file size");
    }

    JsonDocument document;

    const DeserializationError result =
        deserializeJson(
            document,
            file,
            DeserializationOption::NestingLimit(8)
        );

    file.close();

    if (result) {

        return fail("Invalid JSON");
    }

    JsonObjectConst root =
        document.as<JsonObjectConst>();

    if (root.isNull() ||
        root["version"] != 2 ||
        root["width"] != 64 ||
        root["height"] != 32) {

        return fail("Unsupported face format");
    }

    JsonArrayConst layers =
        root["layers"].as<JsonArrayConst>();

    if (layers.size() == 0 ||
        layers.size() > FaceDefinition::MAX_LAYERS) {

        return fail("Invalid layer count");
    }

    staging_.layerCount = 0;

    for (JsonVariantConst item : layers) {

        FaceLayer& layer =
            staging_.layers[
                staging_.layerCount
            ];

        if (!readLayer(
            item.as<JsonObjectConst>(),
            layer
        )) {

            return fail("Invalid face layer");
        }

        for (std::size_t i = 0;
             i < staging_.layerCount;
             ++i) {

            if (std::strcmp(
                layer.id,
                staging_.layers[i].id
            ) == 0) {

                return fail("Duplicate layer id");
            }
        }

        staging_.layerCount++;
    }

    if (!FaceAnimationJsonReader::read(
        root,
        staging_
    )) {

        return fail("Invalid animation definition");
    }

    output = staging_;

    return true;
}

}