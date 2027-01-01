#ifndef ARENA_H
#define ARENA_H
#include "raylib.h"
#include <vector>
#include "hud.h"
#include "troop.h"
#include "projectile.h"

class Arena {
    public:
    Arena();
    ~Arena();
    void draw();
    std::vector<Rectangle> getTroopRecs() const;
    void update(float dt);

    private:
    Texture2D arena;
    Troop kingTowerBlue;
    Troop kingTowerRed;
    Troop princessTowerBlueTop;
    Troop princessTowerBlueBottom;
    Troop princessTowerRedTop;
    Troop princessTowerRedBottom;
    std::vector<Troop> troops;
    std::vector<Projectile> projectiles;
    bool isMiddleDrawn;
    void reset();
    Hud hud;
};

#endif