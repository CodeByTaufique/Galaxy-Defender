#pragma once
#include <vector>
#include "Utility.h"
#include "Bullet.h"
#include "Timer.h"

// ---------------------------------------------------------------------------
// Boss.h
// End-of-level boss enemy. Has a large health pool, an oscillating movement
// pattern, and alternates between missile volleys and a laser attack.
// ---------------------------------------------------------------------------

enum class BossAttackPhase
{
    ENTRANCE,   // scripted descent before the fight begins, no damage taken
    MISSILES,
    LASER,
    SPREAD,     // ring of bullets fired outward, added in the rage phase
    COOLDOWN
};

class Boss
{
public:
    explicit Boss(Vec2 startPosition);

    void update(float dt, Vec2 playerPosition);
    void draw() const;

    bool isAlive() const { return alive; }
    void takeDamage(int amount);

    Vec2 getPosition() const { return position; }
    float getRadius() const { return radius; }
    int getContactDamage() const { return contactDamage; }

    // True while the boss is still making its entrance — collisions and
    // player damage from the boss are suppressed during this window so the
    // fight always starts fairly.
    bool isEntering() const { return phase == BossAttackPhase::ENTRANCE; }

    // True once the boss has dropped below the rage threshold: it moves
    // faster, fires more often, and gains the SPREAD attack.
    bool isEnraged() const { return healthPercent() < 0.35f; }

    // Returns true if the boss's laser is currently active and sweeping,
    // used by Collision for a beam-based hit test rather than bullets.
    bool isLaserActive() const { return phase == BossAttackPhase::LASER; }
    float getLaserX() const { return position.x; }

    // 0..1 remaining health fraction, used only for visual damage-state
    // thresholds (armor breaking, sparking, etc) — never shown as a bar.
    float healthPercent() const { return static_cast<float>(health) / static_cast<float>(maxHealth); }

    std::vector<Bullet>& getBullets() { return bullets; }
    const std::vector<Bullet>& getBullets() const { return bullets; }

private:
    Vec2 position;
    float radius;
    int health;
    int maxHealth;
    int contactDamage;
    bool alive;

    float moveTimer;
    float targetX;
    float bobTimer;

    BossAttackPhase phase;
    Cooldown phaseCooldown;
    Cooldown missileCooldown;
    int missilesFiredThisVolley;
    int armorPlatesLost; // cosmetic: chunks of hull that have broken off

    std::vector<Bullet> bullets;

    void fireMissileVolley(Vec2 playerPosition);
    void fireSpreadRing();
};
