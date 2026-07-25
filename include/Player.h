#pragma once
#include <vector>
#include "Utility.h"
#include "Bullet.h"
#include "Timer.h"

// ---------------------------------------------------------------------------
// Player.h
// The player-controlled ship: movement, shooting, health/shield, lives.
// ---------------------------------------------------------------------------

class Player
{
public:
    Player();

    void update(float dt);
    void draw() const;

    // Input
    void setMoveDirection(float dx, float dy);
    void requestShoot();
    void activateShield();

    // Combat
    void takeDamage(int amount);
    void heal(int amount);
    void addScore(int amount) { score += amount; }

    // Power-ups
    void grantRapidFire(float duration);
    void grantDoubleDamage(float duration);
    void grantShield(float duration);
    void grantExtraLife();

    // State queries
    bool isAlive() const { return lives > 0; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getLives() const { return lives; }
    int getScore() const { return score; }
    int getEnergy() const { return energy; }
    bool isShieldActive() const { return shieldTime > 0.0f; }
    Vec2 getPosition() const { return position; }
    float getRadius() const { return radius; }

    std::vector<Bullet>& getBullets() { return bullets; }
    const std::vector<Bullet>& getBullets() const { return bullets; }

    void reset();

private:
    Vec2 position;
    Vec2 moveDir;
    float speed;
    float radius;

    int health;
    int maxHealth;
    int lives;
    int energy;
    int score;

    bool shootRequested;
    Cooldown fireCooldown;
    float baseFireRate;

    float shieldTime;
    float rapidFireTime;
    float doubleDamageTime;
    float invulnerabilityTime; // brief i-frames after taking damage

    std::vector<Bullet> bullets;

    void fireBullet();
};
