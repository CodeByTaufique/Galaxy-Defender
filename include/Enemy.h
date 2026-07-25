#pragma once
#include <vector>
#include "Utility.h"
#include "Bullet.h"
#include "Timer.h"

// ---------------------------------------------------------------------------
// Enemy.h
// Standard enemy ship. Moves in a simple pattern and periodically fires at
// the player. Different EnemyType values tweak stats and visuals.
// ---------------------------------------------------------------------------

enum class EnemyType
{
    DRONE,      // fast, low health, no shooting
    FIGHTER,    // balanced, shoots straight down
    GUNSHIP     // slow, tanky, shoots more often
};

class Enemy
{
public:
    Enemy(Vec2 position, EnemyType type);

    void update(float dt, Vec2 playerPosition);
    void draw() const;

    bool isAlive() const { return alive; }
    void takeDamage(int amount);
    void die() { alive = false; }

    Vec2 getPosition() const { return position; }
    float getRadius() const { return radius; }
    int getDamage() const { return contactDamage; }
    int getScoreValue() const { return scoreValue; }
    EnemyType getType() const { return type; }

    std::vector<Bullet>& getBullets() { return bullets; }
    const std::vector<Bullet>& getBullets() const { return bullets; }

private:
    Vec2 position;
    Vec2 velocity;
    EnemyType type;

    int health;
    int maxHealth;
    int contactDamage;
    int scoreValue;
    float radius;
    bool alive;

    float sineTimer;
    float sineAmplitude;
    float sineFrequency;
    float baseX;

    Cooldown fireCooldown;
    std::vector<Bullet> bullets;

    void fireAt(Vec2 playerPosition);
};
