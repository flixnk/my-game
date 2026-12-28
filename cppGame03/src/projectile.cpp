#include "projectile.h"

Projectile::Projectile(Vector2 position, Vector2 targetPosition, BulletType bulletType, float dmg, int targetIdentification) {
    pos = position;
    targetPos = targetPosition;
    type = bulletType;
    damage = dmg;
    targetId = targetIdentification;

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
        }
    }
    
    Vector2 directionToEnemy = { pos.x-targetPos.x, pos.y-targetPos.y };

    if (directionToEnemy.x < 0 && abs(directionToEnemy.x) > step) {
        pos.x += step;
    } else if (directionToEnemy.x > 0 && abs(directionToEnemy.x) > step) {
        pos.x -= step;
    } else {
        pos.x = targetPos.x;
    }

    if (directionToEnemy.y < 0 && abs(directionToEnemy.y) > step) {
        pos.y += step;
    } else if (directionToEnemy.y > 0 && abs(directionToEnemy.y) > step) {
        pos.y -= step;
    } else {
        pos.y = targetPos.y;
    }
}

void Projectile::draw() {
    Rectangle source = { 0.0f, 0.0f, float(sprite.width), float(sprite.height) };
    Rectangle dest = { roundf(pos.x-size/2), roundf(pos.y-size/2), size, size };
    DrawTexturePro(sprite, source, dest, {0,0}, 0.0f, WHITE);
}