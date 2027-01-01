#ifndef HUD_H
#define HUD_H
#include "raylib.h"
#include <vector>

class Hud {
    public:
    Hud();
    ~Hud();
    void update(float dt);
    void draw();
    void useElixir(int howMuch) { elixirCount -= howMuch; }
    int getElixirCount() { return elixirCount; }
    void reset();

    private:
    std::vector<Rectangle> placableRecs;
    int elixirCount;
    float elixierGainTimer;
    float nextElixirPercent;
};

#endif