#ifndef ARENA_H
#define ARENA_H
#include "raylib.h"
#include <vector>
#include "hud.h"

constexpr float VIRTUAL_WIDTH = 2560.0f;
constexpr float VIRTUAL_HEIGHT = 1440.0f;
constexpr float TOPPATHY = 226.0f;
constexpr float BOTTOMPATHY = VIRTUAL_HEIGHT-TOPPATHY;
constexpr Rectangle RIVER_MIDDLE = { VIRTUAL_WIDTH/2.0f-50, 260.0f, 100, VIRTUAL_HEIGHT-520 };
constexpr Rectangle RIVER_TOP = { VIRTUAL_WIDTH/2.0f-50, 60.0f, 100, 133 };
constexpr Rectangle RIVER_BOTTOM = { VIRTUAL_WIDTH/2.0f-50, VIRTUAL_HEIGHT-60.0f-133, 100, 133 };

enum TroopType { PRINCESS_TOWER = 0, KING_TOWER = 1, KNIGHT = 2, MUSKETEER = 3 };
enum BulletType { BULLET = 0, ARROW = 1 };

class Arena;
class Projectile;

class Troop {
    public:
    Troop() = default;
    Troop(Vector2 position, Color color, TroopType troopType);
    ~Troop() = default;
    void draw();
    void update(float dt, std::vector<Troop>& troops);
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
    bool isEnemyInRange;
    bool isAttacking;
    int currentFrame;
    float animTimer;
    int numFrames;
    float attackDamage;
    bool hasNoHitbox = true;
    void attack(float dt, Troop *closestEnemy);
};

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
};

class Projectile {
    public:
    Projectile(Vector2 position, BulletType bulletType);
    ~Projectile();
    void draw();
    void update(float dt, Troop target);

    private:
    Vector2 pos;
    Texture2D sprite;
    float speed;
    BulletType type;
    float size;
    void remove();
};


#endif