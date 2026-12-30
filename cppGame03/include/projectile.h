#ifndef PROJECTILE_H
#define PROJECTILE_H
#include "raylib.h"
#include <vector>
#include "troop.h"
#include "utils.h"
#include <cmath>

class Projectile {
    public:
    Projectile(Vector2 position, Vector2 targetPosition, BulletType bulletType, float damage, int targetIdentification);
    ~Projectile();
    void draw();
    void update(float dt, const std::vector<Troop> troops);
    bool isActive() const { return (pos.x != targetPos.x || pos.y != targetPos.y); }
    float getDamage() { return damage; }
    int getTargetId() { return targetId; }

    private:
    Vector2 pos;
    Vector2 targetPos;
    Texture2D sprite;
    float speed;
    BulletType type;
    float size;
    float damage;
    int targetId;
    float rotation;
};

#endif