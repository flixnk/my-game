#ifndef PROJECTILE_H
#define PROJECTILE_H
#include "raylib.h"
#include <vector>
#include "utils.h"

class Projectile {
    public:
    Projectile(Vector2 position, Vector2 targetPosition, BulletType bulletType);
    ~Projectile();
    void draw();
    void update(float dt);
    bool isActive() const { return (pos.x != targetPos.x || pos.y != targetPos.y); }

    private:
    Vector2 pos;
    Vector2 targetPos;
    Texture2D sprite;
    float speed;
    BulletType type;
    float size;
};

#endif