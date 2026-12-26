#include "projectile.h"

Projectile::Projectile(Vector2 position, Vector2 targetPosition, BulletType bulletType) {
    pos = position;
    targetPos = targetPosition;
    type = bulletType;
    switch (type) {
        case (BULLET):
        sprite = LoadTexture("../assets/bullet.png");
        speed = 500.0f;
        size = 10.0f;
        break;

        case (ARROW):
        sprite = LoadTexture("../assets/arrow.png");
        speed = 300.0f;
        size = 50.0f;
        break;
    }
}

Projectile::~Projectile() {}

void Projectile::update(float dt) {
    float step = speed * dt;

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