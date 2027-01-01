#include "hud.h"
#include "arena.h"
#include "raylib.h"
#include "utils.h"

Hud::Hud() {
    elixirCount = 10;
    elixierGainTimer = 0.0f;
    nextElixirPercent = 0.0f;
}

Hud::~Hud() {}

void Hud::update(float dt) {
    const float elixirGainTime = 2.8f;

    if (elixierGainTimer >= elixirGainTime) {
        elixirCount += 1;
        elixierGainTimer = 0.0f;
    } else {
        elixierGainTimer += dt;
    }

    if (elixirCount > 10) {
        elixirCount = 10;
    }

    nextElixirPercent = 1.0f / elixirGainTime * elixierGainTimer;
}

void Hud::draw() {

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        const int rectangleDistance = 58;
        Vector2 virtualMousePosition = { GetMousePosition().x/GetScreenWidth()*VIRTUAL_WIDTH, GetMousePosition().y/GetScreenHeight()*VIRTUAL_HEIGHT };

        if (virtualMousePosition.x < VIRTUAL_WIDTH/2) {
            Troop previewTroop(virtualMousePosition, DARKBLUE, KNIGHT);
            Vector2 startPos = { 135, 86 };

            for (int i = 0; i<VIRTUAL_WIDTH/2.0f-30.0f; i++) {
                for (int j = 0; j<VIRTUAL_HEIGHT-startPos.y-290.0f; j++) {
                    if (i % rectangleDistance == 0 && j % rectangleDistance == 0) {
                        DrawRectangle(startPos.x+j, startPos.y+i, rectangleDistance-5.0f, rectangleDistance-5.0f, Fade(WHITE, 0.2f));

                        Rectangle tile = { startPos.x+j, startPos.y+i, rectangleDistance-5.0f, rectangleDistance-5.0f };
                        if (CheckCollisionPointRec(virtualMousePosition, { startPos.x+j, startPos.y+i, (float)rectangleDistance, (float)rectangleDistance })) {
                            Vector2 center = { tile.x + tile.width / 2.0f, tile.y + tile.height / 2.0f };
                            previewTroop.drawPreview(center);
                        }
                    }
                }
            }
        } else {
            Troop previewTroop(virtualMousePosition, RED, MUSKETEER);
            Vector2 startPos = { 1328, 86 };

            for (int i = 0; i<VIRTUAL_WIDTH/2.0f-30.0f; i++) {
                for (int j = 0; j<VIRTUAL_HEIGHT-startPos.y-290.0f; j++) {
                    if (i % rectangleDistance == 0 && j % rectangleDistance == 0) {
                        DrawRectangle(startPos.x+j, startPos.y+i, rectangleDistance-5.0f, rectangleDistance-5.0f, Fade(WHITE, 0.2f));

                        Rectangle tile = { startPos.x+j, startPos.y+i, rectangleDistance-5.0f, rectangleDistance-5.0f };
                        if (CheckCollisionPointRec(virtualMousePosition, { startPos.x+j, startPos.y+i, (float)rectangleDistance, (float)rectangleDistance })) {
                            Vector2 center = { tile.x + tile.width / 2.0f, tile.y + tile.height / 2.0f };
                            previewTroop.drawPreview(center);
                        }
                    }
                }
            }
        }
    }

    DrawText(TextFormat("YOUR ELIXIR: %d", elixirCount), 100, 100, 20, PURPLE);

    const float buffer = 150.0f;
    const float gap = 20.0f;
    const float barWidth = VIRTUAL_WIDTH-buffer*2.0f;
    const float singleBarWidth = (barWidth-9*gap)/10.0f;

    for (int i = 0; i < 10; i++) {
        DrawRectangle(buffer+i*(singleBarWidth+gap), VIRTUAL_HEIGHT-80.0f, singleBarWidth, 50, GRAY);
    }

    for (int i = 0; i < elixirCount; i++) {
        DrawRectangle(buffer+i*(singleBarWidth+gap), VIRTUAL_HEIGHT-80.0f, singleBarWidth, 50, PURPLE);
    }

    if (elixirCount < 10) {
        DrawRectangle(buffer+elixirCount*(singleBarWidth+gap), VIRTUAL_HEIGHT-80.0f, singleBarWidth*nextElixirPercent, 50, PURPLE);
    }
}

void Hud::reset() {
    elixirCount = 0;
    elixierGainTimer = 0.0f;
    nextElixirPercent = 0.0f;
}