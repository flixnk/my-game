#include "projectile.h"
#include "raylib.h"
#include "utils.h"

Projectile::Projectile(Vector2 position, Vector2 targetPosition, BulletType bulletType, float dmg, int targetIdentification) {
    pos = position;
    targetPos = targetPosition;
    type = bulletType;
    damage = dmg;
    targetId = targetIdentification;
    rotation = 0.0f;

    switch (type) {
        case (BULLET):
        sprite = LoadTexture("../assets/bullet.png");
        speed = 500.0f;
        size = 10.0f;
        break;

        case (ARROW):
        sprite = LoadTexture("../assets/arrow.png");
        speed = 300.0f;
        size = 30.0f;
        break;
    }
}

Projectile::~Projectile() {}

void Projectile::update(float dt, const std::vector<Troop> troops) {
    float step = speed * dt;

    for (auto& troop : troops) {
        if (troop.getId() == targetId) {
            targetPos = troop.getPosition();

            if (troop.getIsFlying()) {
                targetPos.y -= FLYING_HEIGHT;
            }
        }
    }
    
    Vector2 toTarget = Vector2Subtract(targetPos, pos);
    float distance = Vector2Length(toTarget);

    if (distance <= step) {
        pos = targetPos;
        return;
    }

    rotation = atan2f(toTarget.y, toTarget.x) * RAD2DEG + 180.0f;

    Vector2 dir = Vector2Normalize(toTarget);
    pos.x += dir.x * step;
    pos.y += dir.y * step;
}

void Projectile::draw() {
    Rectangle source = { 0.0f, 0.0f, float(sprite.width), float(sprite.height) };
    Rectangle dest = { roundf(pos.x), roundf(pos.y), size, size };
    Vector2 origin = { size/2.0f, size/2.0f };

    DrawTexturePro(sprite, source, dest, origin, rotation, WHITE);
}