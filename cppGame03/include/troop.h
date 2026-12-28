#ifndef TROOP_H
#define TROOP_H
#include "raylib.h"
#include <vector>
#include "utils.h"
#include "raymath.h"

class Projectile;

class Troop {
    public:
    Troop() = default;
    Troop(Vector2 position, Color color, TroopType troopType);
    ~Troop() = default;
    void draw();
    void update(float dt, std::vector<Troop>& troops, std::vector<Projectile>& projectiles);
    Rectangle getHitbox() const;
    Color getTeam() const { return team; }
    float getHealth() const { return health; }
    float getDistanceToTroop(Troop otherTroop) const;
    bool isDead() const { return health <= 0.0f; }
    void takeDamage(float damage) { health -= damage; }
    bool isRiverBetween(Troop otherTroop);
    Vector2 getPosition() const { return pos; }
    void setPosition(Vector2 newPos) { pos = newPos; }
    void drawPreview(Vector2 pos, Troop troop);
    int getId() const { return id; }

    private:
    Vector2 pos;
    float maxHealth;
    float health;
    Color team;
    float speed;
    float size;
    float attackRange;
    float sightRange;
    Texture2D sprite;
    TroopType type;
    float attackSpeed;
    bool isEnemyInRange;
    bool isAttacking;
    int currentFrame;
    float animTimer;
    float attackTimer;
    int numFrames;
    float attackDamage;
    bool hasNoHitbox = true;
    void attack(float dt, Troop *closestEnemy, std::vector<Projectile>& projectiles);
    int id;
};

#endif