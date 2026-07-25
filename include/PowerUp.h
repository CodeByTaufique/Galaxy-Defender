#pragma once
#include "Utility.h"

// ---------------------------------------------------------------------------
// PowerUp.h
// Collectible dropped by destroyed enemies/asteroids. Falls slowly toward
// the bottom of the screen; Game.cpp applies the effect on pickup.
// ---------------------------------------------------------------------------

enum class PowerUpType
{
    HEALTH,
    SHIELD,
    DOUBLE_DAMAGE,
    RAPID_FIRE,
    BOMB,
    ENERGY,
    EXTRA_LIFE
};

class PowerUp
{
public:
    PowerUp(Vec2 position, PowerUpType type);

    void update(float dt);
    void draw() const;

    bool isAlive() const { return alive; }
    void collect() { alive = false; }

    Vec2 getPosition() const { return position; }
    float getRadius() const { return radius; }
    PowerUpType getType() const { return type; }

private:
    Vec2 position;
    PowerUpType type;
    float radius;
    bool alive;
    float bobTimer;
    float baseY_velocity;
};
