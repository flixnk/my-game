#include "arena.h"
#include "projectile.h"
#include "raylib.h"
#include <algorithm>
#include <vector>
#include "utils.h"

Arena::Arena() {
    arena = LoadTexture("../assets/arena.png");
    isMiddleDrawn = false;

    kingTowerBlue = Troop({ VIRTUAL_WIDTH/9, VIRTUAL_HEIGHT/2 }, DARKBLUE, KING_TOWER);
    kingTowerRed = Troop({ VIRTUAL_WIDTH/9*8, VIRTUAL_HEIGHT/2 }, RED, KING_TOWER);
    princessTowerBlueTop = Troop({ VIRTUAL_WIDTH/9*2,TOPPATHY }, DARKBLUE, PRINCESS_TOWER);
    princessTowerBlueBottom = Troop({ VIRTUAL_WIDTH/9*2,BOTTOMPATHY }, DARKBLUE, PRINCESS_TOWER);
    princessTowerRedTop = Troop({ VIRTUAL_WIDTH/9*7,TOPPATHY }, RED, PRINCESS_TOWER);
    princessTowerRedBottom = Troop({ VIRTUAL_WIDTH/9*7,BOTTOMPATHY }, RED, PRINCESS_TOWER);

    troops.push_back(kingTowerBlue);
    troops.push_back(kingTowerRed);
    troops.push_back(princessTowerBlueTop);
    troops.push_back(princessTowerBlueBottom);
    troops.push_back(princessTowerRedTop);
    troops.push_back(princessTowerRedBottom);
}

Arena::~Arena() {
    UnloadTexture(arena);
}

void Arena::draw() {
    Rectangle source = { 0, 0, float(arena.width), float(arena.height) };
    Rectangle dest = { 0, 0, VIRTUAL_WIDTH, VIRTUAL_HEIGHT };
    DrawTexturePro(arena, source, dest, { 0.0f, 0.0f }, 0.0f, WHITE);

    for (auto& troop : troops) {
        troop.draw();
    }

    for (auto& projectile : projectiles) {
        projectile.draw();
    }

    if (isMiddleDrawn) {
        DrawRectangle(VIRTUAL_WIDTH/2, 0, 5, VIRTUAL_HEIGHT, GREEN);
        DrawRectangle(0, VIRTUAL_HEIGHT/2, VIRTUAL_WIDTH, 5, GREEN);
    }

    hud.draw();
}

std::vector<Rectangle> Arena::getTroopRecs() const {
    std::vector<Rectangle> troopRecs;
    
    for (auto& troop : troops) {
        troopRecs.push_back(troop.getHitbox());
    }

    return troopRecs;
}

void Arena::update(float dt) {
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        Vector2 virtualMousePos = { GetMousePosition().x/GetScreenWidth()*VIRTUAL_WIDTH, GetMousePosition().y/GetScreenHeight()*VIRTUAL_HEIGHT };

        if (virtualMousePos.x < VIRTUAL_WIDTH/2.0f) {
            if (hud.getElixirCount() >= 4) {
                troops.push_back(Troop(virtualMousePos, DARKBLUE, HOG_RIDER));
                hud.useElixir(4);
            }
            
        } else {
            if (hud.getElixirCount() >= 4) {
                troops.push_back(Troop(virtualMousePos, RED, BALLOON));
                hud.useElixir(4);
            }
        }
    }

    //Show screen middle for debugging
    if (IsKeyPressed(KEY_F1)) {
        isMiddleDrawn = !isMiddleDrawn;
    }

    //Iterate through all troops and update them
    for (auto& troop : troops) {
        troop.update(dt, troops, projectiles);
    }

    for (auto& projectile : projectiles) {
        projectile.update(dt, troops);

        if (!projectile.isActive()) {
            for (auto& troop : troops) {
                if (troop.getId() == projectile.getTargetId()) {
                    troop.takeDamage(projectile.getDamage());
                }
            }
        }
    }

    hud.update(dt);

    bool activateBlueKing = false;
    bool activateRedKing = false;

    for (const auto& troop : troops) {
        if (troop.isDead() && troop.getType() == PRINCESS_TOWER) {
            if (ColorIsEqual(troop.getTeam(), DARKBLUE)) {
                activateBlueKing = true;
            } else if (ColorIsEqual(troop.getTeam(), RED)) {
                activateRedKing = true;
            }
        }
    }

    if (activateBlueKing || activateRedKing) {
        for (auto& troop : troops) {
            if (troop.getType() == KING_TOWER) {
                if ((activateBlueKing && ColorIsEqual(troop.getTeam(), DARKBLUE)) ||
                    (activateRedKing && ColorIsEqual(troop.getTeam(), RED))) {
                    troop.activate();
                }
            }
        }
    }

    troops.erase(
        std::remove_if(troops.begin(), troops.end(), [](const Troop& troop) {
            return troop.isDead();
        }),
        troops.end()
    );

    projectiles.erase(
        std::remove_if(projectiles.begin(), projectiles.end(), [](const Projectile& projectile) { return !projectile.isActive(); }),
        projectiles.end()
    );

    if (IsKeyPressed(KEY_R)) {
        reset();
    }

    if (IsKeyPressed(KEY_U)) {
        hud.useElixir(-10);
    }
}

void Arena::reset() {
    troops.clear();
    projectiles.clear();
    hud.reset();
    
    kingTowerBlue = Troop({ VIRTUAL_WIDTH/9, VIRTUAL_HEIGHT/2 }, DARKBLUE, KING_TOWER);
    kingTowerRed = Troop({ VIRTUAL_WIDTH/9*8, VIRTUAL_HEIGHT/2 }, RED, KING_TOWER);
    princessTowerBlueTop = Troop({ VIRTUAL_WIDTH/9*2,TOPPATHY }, DARKBLUE, PRINCESS_TOWER);
    princessTowerBlueBottom = Troop({ VIRTUAL_WIDTH/9*2,BOTTOMPATHY }, DARKBLUE, PRINCESS_TOWER);
    princessTowerRedTop = Troop({ VIRTUAL_WIDTH/9*7,TOPPATHY }, RED, PRINCESS_TOWER);
    princessTowerRedBottom = Troop({ VIRTUAL_WIDTH/9*7,BOTTOMPATHY }, RED, PRINCESS_TOWER);

    troops.push_back(kingTowerBlue);
    troops.push_back(kingTowerRed);
    troops.push_back(princessTowerBlueTop);
    troops.push_back(princessTowerBlueBottom);
    troops.push_back(princessTowerRedTop);
    troops.push_back(princessTowerRedBottom);
}