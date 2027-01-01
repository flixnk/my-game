#include "troop.h"
#include "arena.h"
#include "raylib.h"
#include "utils.h"

Troop::Troop(Vector2 position, Color color, TroopType troopType) {
    pos = position;
    team = color;
    type = troopType;
    currentFrame = 0;
    animTimer = 0.0f;
    static int nextId = 0;
    id = nextId;
    nextId++;
    flashingRedTimer = 0.0f;

    switch (type) {
        case PRINCESS_TOWER:
        maxHealth = 2000.0f;
        health = maxHealth;
        attackDamage = 60.0f;
        attackRange = 650.0f;
        sightRange = attackRange;
        speed = 0.0f;
        size = 70.0f;
        sprite = LoadTexture("../assets/princessTower.png");
        numFrames = 3;
        attackSpeed = 1.0f;
        isFlying = false;
        canSeeFlying = true;
        attackTowerOnly = false;
        isABuilding = true;
        break;

        case KING_TOWER:
        maxHealth = 4000.0f;
        health = maxHealth;
        attackDamage = 60.0f;
        attackRange = 650.0f;
        sightRange = attackRange;
        speed = 0.0f;
        size = 100.0f;
        sprite = LoadTexture("../assets/princessTower.png");
        numFrames = 3;
        attackSpeed = 1.0f;
        isFlying = false;
        canSeeFlying = true;
        attackTowerOnly = false;
        isABuilding = true;
        isActive = false;
        break;

        case KNIGHT:
        maxHealth = 600.0f;
        health = maxHealth;
        attackDamage = 90.0f;
        attackRange = 40.0f;
        sightRange = 600.0f;
        speed = 150.0f;
        size = 50.0f;
        sprite = LoadTexture("../assets/knight.png");
        numFrames = 3;
        attackSpeed = 1.0f;
        isFlying = false;
        canSeeFlying = false;
        attackTowerOnly = false;
        isABuilding = false;
        elixirCost = 3;
        break;

        case MUSKETEER:
        maxHealth = 300.0f;
        health = maxHealth;
        attackDamage = 100.0f;
        attackRange = 200.0f;
        sightRange = 600.0f;
        speed = 150.0f;
        size = 40.0f;
        sprite = LoadTexture("../assets/musketeer.png");
        numFrames = 3;
        attackSpeed = 1.0f;
        isFlying = false;
        canSeeFlying = true;
        attackTowerOnly = false;
        isABuilding = false;
        elixirCost = 4;
        break;

        case HOG_RIDER:
        maxHealth = 500.0f;
        health = maxHealth;
        attackDamage = 150.0f;
        attackRange = 40.0f;
        sightRange = 600.0f;
        speed = 250.0f;
        size = 40.0f;
        sprite = LoadTexture("../assets/hogRider.png");
        numFrames = 3;
        attackSpeed = 1.0f;
        isFlying = false;
        canSeeFlying = false;
        attackTowerOnly = true;
        isABuilding = false;
        canJumpOverRiver = true;
        elixirCost = 4;
        break;

        case BALLOON:
        maxHealth = 600.0f;
        health = maxHealth;
        attackDamage = 800.0f;
        attackRange = 41.0f;
        sightRange = 600.0f;
        speed = 80.0f;
        size = 80.0f;
        sprite = LoadTexture("../assets/balloon.png");
        numFrames = 3;
        attackSpeed = 3.0f;
        isFlying = true;
        canSeeFlying = false;
        attackTowerOnly = true;
        isABuilding = false;
        elixirCost = 5;
        break;
    }
    attackTimer = attackSpeed;
}

void Troop::update(float dt, std::vector<Troop>& troops, std::vector<Projectile>& projectiles) {
    float step = speed * dt;

    Rectangle hitbox = getHitbox();

    if (isFlying) {
        hitbox.y -= FLYING_HEIGHT;
    }
    

    bool isEnemyInRange = false;
    bool isAttacking = false;

    bool blockedToRight = false;
    bool blockedToLeft = false;
    bool blockedAbove = false;
    bool blockedBelow = false;
    
    std::vector<Rectangle> obstacles;

    //flying troops only get blocked by flying troops
    if (isFlying) {
        for (auto& troop : troops) {
            if (&troop == this || !troop.getIsFlying()) {
                continue;
            }
            obstacles.push_back(troop.getHitbox());
        }
        //ground troops only get blocked by ground troops
    } else {
        for (auto& troop : troops) {
            if (&troop == this || troop.getIsFlying()) {
                continue;
            }
            obstacles.push_back(troop.getHitbox());
        }
    }

    if (!canJumpOverRiver && !isFlying) {
        obstacles.push_back(RIVER_MIDDLE);
        obstacles.push_back(RIVER_BOTTOM);
        obstacles.push_back(RIVER_TOP);
    }
    

    for (auto& obstacle : obstacles) {
        if (CheckCollisionRecs({hitbox.x+step, hitbox.y, hitbox.width, hitbox.height}, obstacle)) {
            blockedToRight = true;
        }
        if (CheckCollisionRecs({hitbox.x-step, hitbox.y, hitbox.width, hitbox.height}, obstacle)) {
            blockedToLeft = true;
        }
        if (CheckCollisionRecs({hitbox.x, hitbox.y+step, hitbox.width, hitbox.height}, obstacle)) {
            blockedBelow = true;
        }
        if (CheckCollisionRecs({hitbox.x, hitbox.y-step, hitbox.width, hitbox.height}, obstacle)) {
            blockedAbove = true;
        }
    }

    Troop* closestEnemy = nullptr;

    
    for (auto& troop : troops) {
        //skip the troop if it's the same troop, if it's on your team, if it only attacks buildings and the troop isn't a building, if it's inactive (e.g. king tower)
        if (&troop == this || ColorIsEqual(team, troop.getTeam()) || getAttackTowerOnly() && !troop.getIsABuilding() || !isActive) {
            continue;
        }

        if (getAttackTowerOnly()) {
            if (CheckCollisionCircleRec(pos, sightRange, troop.getHitbox())) {
                isEnemyInRange = true;

                if (closestEnemy == nullptr || getDistanceToTroop(troop) < getDistanceToTroop(*closestEnemy)) {
                    closestEnemy = &troop;
                }

                if (CheckCollisionCircleRec(pos, attackRange, troop.getHitbox())) {
                    isAttacking = true;
                }
            }
            //Grounded troops that also attack troops
        } else if (CheckCollisionCircleRec(pos, sightRange, troop.getHitbox())) {
            isEnemyInRange = true;

            if (closestEnemy == nullptr || getDistanceToTroop(troop) < getDistanceToTroop(*closestEnemy)) {
                closestEnemy = &troop;
            }

            if (CheckCollisionCircleRec(pos, attackRange, troop.getHitbox())) {
                isAttacking = true;
            }
        }
    }

    const float frameDuration = 0.2f;

    if (isAttacking) {
        animTimer += dt;
        if (animTimer >= frameDuration) {
            animTimer = 0.0f;
            currentFrame = (currentFrame == 1) ? 2 : 1;
        }
    } else {
        animTimer += dt;
        if (animTimer >= frameDuration) {
            animTimer = 0.0f;
            currentFrame = (currentFrame == 0) ? 1 : 0;
        }
    }
    
    if (isAttacking) {
        attack(dt, closestEnemy, projectiles);
    }  else if (isEnemyInRange && !isRiverBetween(*closestEnemy)) {
        const bool blocked = blockedAbove || blockedBelow || blockedToLeft || blockedToRight;

        Vector2 toTarget = Vector2Subtract(closestEnemy->getPosition(), pos);
        float distance = Vector2Length(toTarget);

        if (distance <= step) {
            pos = closestEnemy->getPosition();
            return;
        }

        if (!blocked) {
            Vector2 dir = Vector2Normalize(toTarget);
            pos.x += dir.x * step;
            pos.y += dir.y * step;
        }
        
    } else {
        float distanceToTopPath = abs(pos.y-TOPPATHY);
        float distanceToBottomPath = abs(pos.y-BOTTOMPATHY);

        if (pos.y > VIRTUAL_HEIGHT/2.0f) {
            if (pos.y < BOTTOMPATHY && !blockedBelow && distanceToBottomPath > step) {
                pos.y += step;
            } else if (!blockedAbove && distanceToBottomPath > step) {
                pos.y -= step;
            }
        } else {
            if (pos.y < TOPPATHY && !blockedBelow && distanceToTopPath > step) {
                pos.y += step;
            } else if (!blockedAbove && distanceToTopPath > step) {
                pos.y -= step;
            }
        }
        
        if (ColorIsEqual(team, DARKBLUE) && !blockedToRight) {
            pos.x += step;
        } else if (ColorIsEqual(team, RED) && !blockedToLeft) {
            pos.x -= step;
        }
    }

    if (isFlashingRed) {
        const float redDuration = 0.3f;
        
        flashingRedTimer += dt;

        if (flashingRedTimer > redDuration) {
            isFlashingRed = false;
            flashingRedTimer = 0.0f;
        }
    }
}

Rectangle Troop::getHitbox() const {
    Rectangle hitbox = { pos.x-size/2, pos.y-size/2, size, size };
    return hitbox;
}

void Troop::draw() {
    float healthBarWidth = 80.0f;
    float healthBarHeight = pos.y-size*0.8f;

    if (isFlying) {
        healthBarHeight -= FLYING_HEIGHT;
    }

    Rectangle healthbarTop = { pos.x - healthBarWidth/2.0f, healthBarHeight, healthBarWidth, 10.0f };
    DrawRectangleRec(healthbarTop, DARKGRAY);

    float healthRemainingPercent = health/maxHealth;
    Rectangle healthBarBelow = { healthbarTop.x, healthBarHeight, healthbarTop.width*healthRemainingPercent, healthbarTop.height };
    DrawRectangleRec(healthBarBelow, team);

    if (health != maxHealth) {
        DrawText(TextFormat("%.0f", health), healthBarBelow.x+2.0f, healthBarBelow.y+1.0f, 10.0f, BLACK);
    }
    
    float frameWidth = float(sprite.width) / numFrames;
    float drawWidth = ColorIsEqual(team, RED) ? -frameWidth : frameWidth;
    Rectangle source = { currentFrame * frameWidth, 0.0f, drawWidth, float(sprite.height) };
    Rectangle dest = { roundf(pos.x-size/2), roundf(pos.y-size/2), size, size };

    if (isFlying) {
        dest.y -= FLYING_HEIGHT;
    }

    if (isFlashingRed) {
        DrawTexturePro(sprite, source, dest, {0,0}, 0.0f, RED);
    } else {
        DrawTexturePro(sprite, source, dest, {0,0}, 0.0f, WHITE);
    }
}

float Troop::getDistanceToTroop(Troop otherTroop) const {
    return Vector2Distance(pos, otherTroop.pos);
}

bool Troop::isRiverBetween(Troop otherTroop) {
    bool isTopRiverBetween = CheckCollisionLineRec(pos, otherTroop.getPosition(), RIVER_TOP);
    bool isMiddleRiverBetween = CheckCollisionLineRec(pos, otherTroop.getPosition(), RIVER_MIDDLE);
    bool isBottomRiverBetween = CheckCollisionLineRec(pos, otherTroop.getPosition(), RIVER_BOTTOM);

    return isTopRiverBetween || isMiddleRiverBetween || isBottomRiverBetween;
}

void Troop::drawPreview(Vector2 pos) {
    setPosition(pos);

    float frameWidth = float(sprite.width) / numFrames;
    float drawWidth = ColorIsEqual(team, RED) ? -frameWidth : frameWidth;
    Rectangle source = { currentFrame * frameWidth, 0.0f, drawWidth, float(sprite.height) };
    Rectangle dest = { roundf(pos.x-size/2), roundf(pos.y-size/2), size, size };
    DrawTexturePro(sprite, source, dest, {0,0}, 0.0f, Fade(team, 0.4f));
}

void Troop::attack(float dt, Troop *closestEnemy, std::vector<Projectile>& projectiles) {

    if (attackTimer >= attackSpeed) {
        attackTimer = 0.0f;
        if (type == MUSKETEER || type == KING_TOWER) {
            Vector2 targetPos = closestEnemy->getPosition();
            projectiles.push_back(Projectile(pos, targetPos, BULLET, attackDamage, closestEnemy->getId()));
        } else if (type == PRINCESS_TOWER) {
            Vector2 targetPos = closestEnemy->getPosition();
            projectiles.push_back(Projectile(pos, targetPos, ARROW, attackDamage, closestEnemy->getId()));
        } else {
            closestEnemy->takeDamage(attackDamage);
        }
    } else {
        attackTimer += dt;
    }
}

void Troop::takeDamage(float damage) {
    health -= damage;
    isFlashingRed = true;
    flashingRedTimer = 0.0f;
}