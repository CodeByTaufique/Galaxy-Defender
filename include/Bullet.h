#pragma once
#include "Utility.h"

// ---------------------------------------------------------------------------
// Bullet.h
// A single projectile fired by either the player or an enemy/boss.
// ---------------------------------------------------------------------------

enum class BulletOwner
{
    PLAYER,
    ENEMY
};

class Bullet
{
public:
    Bullet(Vec2 position, Vec2 velocity, int damage, BulletOwner owner,
           float r, float g, float b);

    void update(float dt);
    void draw() const;

    bool isAlive() const { return alive; }
    void kill() { alive = false; }

    Vec2 getPosition() const { return position; }
    float getRadius() const { return radius; }
    int getDamage() const { return damage; }
    BulletOwner getOwner() const { return owner; }

private:
    Vec2 position;
    Vec2 velocity;
    int damage;
    BulletOwner owner;
    float radius;
    bool alive;

    // Color
    float colorR, colorG, colorB;
};
