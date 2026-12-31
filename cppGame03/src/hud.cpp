#include "hud.h"
#include "arena.h"
#include "raylib.h"

Hud::Hud() {}

Hud::~Hud() {}

void Hud::update(float dt) {
    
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
            previewTroop.drawPreview(virtualMousePosition);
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
}