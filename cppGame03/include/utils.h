#ifndef UTILS_H
#define UTILS_H
#include "raylib.h"

bool CheckCollisionLineRec(Vector2 startPos, Vector2 endPos, Rectangle rec);

constexpr float VIRTUAL_WIDTH = 2560.0f;
constexpr float VIRTUAL_HEIGHT = 1440.0f;
constexpr float TOPPATHY = 226.0f;
constexpr float BOTTOMPATHY = VIRTUAL_HEIGHT-TOPPATHY;
constexpr float FLYING_HEIGHT = 60.0f;
constexpr Rectangle RIVER_MIDDLE = { VIRTUAL_WIDTH/2.0f-50, 260.0f, 100, VIRTUAL_HEIGHT-520 };
constexpr Rectangle RIVER_TOP = { VIRTUAL_WIDTH/2.0f-50, 60.0f, 100, 133 };
constexpr Rectangle RIVER_BOTTOM = { VIRTUAL_WIDTH/2.0f-50, VIRTUAL_HEIGHT-60.0f-133, 100, 133 };

enum TroopType { PRINCESS_TOWER = 0, KING_TOWER = 1, KNIGHT = 2, MUSKETEER = 3, HOG_RIDER = 4, BALLOON = 5 };
enum BulletType { BULLET = 0, ARROW = 1 };

#endif