#include "Boss.h"
#include <algorithm>
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

static const float WORLD_WIDTH = 800.0f;
static const float WORLD_HEIGHT = 600.0f;

Boss::Boss(Vec2 startPosition)
    : position(Vec2(startPosition.x, WORLD_HEIGHT + 80.0f)), // starts off-screen, descends in
      radius(72.0f), maxHealth(1000), contactDamage(30), alive(true),
      moveTimer(0.0f), targetX(startPosition.x), bobTimer(0.0f),
      phase(BossAttackPhase::ENTRANCE), missilesFiredThisVolley(0),
      armorPlatesLost(0)
{
    health = maxHealth;
    phaseCooldown.start(0.0f);
}

void Boss::takeDamage(int amount)
{
    if (phase == BossAttackPhase::ENTRANCE) return; // invulnerable during the intro

    health -= amount;
    if (health <= 0)
    {
        health = 0;
        alive = false;
    }

    // Every ~250 damage, cosmetically "lose" an armor plate (up to 3).
    int platesEarned = (maxHealth - health) / 250;
    if (platesEarned > armorPlatesLost) armorPlatesLost = std::min(platesEarned, 3);
}

void Boss::fireMissileVolley(Vec2 playerPosition)
{
    Vec2 dir = (playerPosition - position).normalized();
    float baseAngle = std::atan2(dir.y, dir.x);
    int shots = isEnraged() ? 5 : 3;

    for (int i = 0; i < shots; ++i)
    {
        float offset = static_cast<float>(i) - static_cast<float>(shots - 1) * 0.5f;
        float angle = baseAngle + Utility::degToRad(offset * 12.0f);
        Vec2 vel(std::cos(angle) * 240.0f, std::sin(angle) * 240.0f);
        bullets.emplace_back(position, vel, 15, BulletOwner::ENEMY, 1.0f, 0.5f, 0.0f);
    }
}

void Boss::fireSpreadRing()
{
    const int count = 16;
    for (int i = 0; i < count; ++i)
    {
        float angle = Utility::degToRad(360.0f * static_cast<float>(i) / count);
        Vec2 vel(std::cos(angle) * 180.0f, std::sin(angle) * 180.0f);
        bullets.emplace_back(position, vel, 10, BulletOwner::ENEMY, 0.9f, 0.1f, 0.6f);
    }
}

void Boss::update(float dt, Vec2 playerPosition)
{
    bobTimer += dt;

    // --- Entrance: descend from above the screen into fight position ---
    if (phase == BossAttackPhase::ENTRANCE)
    {
        float targetY = WORLD_HEIGHT - 110.0f;
        position.y = Utility::lerp(position.y, targetY, dt * 1.1f);
        if (position.y - targetY < 2.0f)
        {
            position.y = targetY;
            phase = BossAttackPhase::COOLDOWN;
            phaseCooldown.start(1.2f);
        }
        return; // no attacks, no horizontal movement yet — let the entrance read clearly
    }

    // Horizontal weaving movement pattern, faster once enraged.
    float moveSpeed = isEnraged() ? 1.6f : 0.8f;
    moveTimer += dt;
    if (moveTimer > (isEnraged() ? 1.8f : 3.0f))
    {
        moveTimer = 0.0f;
        targetX = Utility::randomFloat(radius + 20.0f, WORLD_WIDTH - radius - 20.0f);
    }
    position.x = Utility::lerp(position.x, targetX, dt * moveSpeed);
    // Slight vertical bob so the boss never feels static.
    position.y = (WORLD_HEIGHT - 110.0f) + std::sin(bobTimer * 1.4f) * 10.0f;

    // Attack phase state machine.
    phaseCooldown.update(dt);
    missileCooldown.update(dt);

    switch (phase)
    {
        case BossAttackPhase::COOLDOWN:
            if (phaseCooldown.isReady())
            {
                int roll = missilesFiredThisVolley % (isEnraged() ? 3 : 2);
                if (roll == 0) phase = BossAttackPhase::MISSILES;
                else if (roll == 1) phase = BossAttackPhase::LASER;
                else phase = BossAttackPhase::SPREAD;

                float phaseDuration = 2.5f;
                if (phase == BossAttackPhase::LASER) phaseDuration = 1.5f;
                if (phase == BossAttackPhase::SPREAD) phaseDuration = 0.3f;

                phaseCooldown.start(phaseDuration);
                missileCooldown.start(0.0f);
            }
            break;

        case BossAttackPhase::MISSILES:
            if (missileCooldown.isReady())
            {
                fireMissileVolley(playerPosition);
                missileCooldown.start(isEnraged() ? 0.28f : 0.4f);
                missilesFiredThisVolley++;
            }
            if (phaseCooldown.isReady())
            {
                phase = BossAttackPhase::COOLDOWN;
                phaseCooldown.start(isEnraged() ? 0.8f : 1.5f);
            }
            break;

        case BossAttackPhase::LASER:
            if (phaseCooldown.isReady())
            {
                phase = BossAttackPhase::COOLDOWN;
                phaseCooldown.start(isEnraged() ? 1.2f : 2.0f);
                missilesFiredThisVolley++;
            }
            break;

        case BossAttackPhase::SPREAD:
            if (phaseCooldown.isReady())
            {
                fireSpreadRing();
                phase = BossAttackPhase::COOLDOWN;
                phaseCooldown.start(isEnraged() ? 1.0f : 1.8f);
                missilesFiredThisVolley++;
            }
            break;

        default:
            break;
    }

    for (auto& b : bullets) b.update(dt);
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
                        [](const Bullet& b) { return !b.isAlive(); }),
        bullets.end());
}

void Boss::draw() const
{
    for (const auto& b : bullets) b.draw();

    // Laser beam sweeping straight down from the boss.
    if (phase == BossAttackPhase::LASER)
    {
        // Warning glow around the beam for readability/intimidation.
        glColor4f(1.0f, 0.3f, 0.3f, 0.25f);
        glBegin(GL_QUADS);
        glVertex2f(position.x - 16.0f, position.y);
        glVertex2f(position.x + 16.0f, position.y);
        glVertex2f(position.x + 16.0f, -50.0f);
        glVertex2f(position.x - 16.0f, -50.0f);
        glEnd();

        glColor4f(1.0f, 0.15f, 0.15f, 0.9f);
        glBegin(GL_QUADS);
        glVertex2f(position.x - 6.0f, position.y);
        glVertex2f(position.x + 6.0f, position.y);
        glVertex2f(position.x + 6.0f, -50.0f);
        glVertex2f(position.x - 6.0f, -50.0f);
        glEnd();

        glColor4f(1.0f, 0.9f, 0.9f, 0.9f);
        glBegin(GL_QUADS);
        glVertex2f(position.x - 1.5f, position.y);
        glVertex2f(position.x + 1.5f, position.y);
        glVertex2f(position.x + 1.5f, -50.0f);
        glVertex2f(position.x - 1.5f, -50.0f);
        glEnd();
    }

    float hp = healthPercent();
    bool enraged = isEnraged();

    glPushMatrix();
    glTranslatef(position.x, position.y, 0.0f);

    // Enraged pulsing red aura — big visual "this thing is dangerous now" tell.
    if (enraged)
    {
        float pulse = 0.5f + 0.5f * std::sin(bobTimer * 8.0f);
        glColor4f(1.0f, 0.15f, 0.1f, 0.15f + 0.15f * pulse);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0f, 0.0f);
        for (int i = 0; i <= 24; ++i)
        {
            float a = Utility::degToRad(static_cast<float>(i) * 15.0f);
            glVertex2f(std::cos(a) * (radius + 20.0f), std::sin(a) * (radius + 20.0f) * 0.75f);
        }
        glEnd();
    }

    // --- Rear engine glow (huge, since this is a capital-scale ship) ---
    for (int side = -1; side <= 1; side += 2)
    {
        float ex = side * radius * 0.55f;
        float flick = 0.8f + 0.2f * std::sin(bobTimer * 10.0f + side);
        glColor4f(0.7f, 0.2f * flick, 0.9f, 0.85f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(ex, -radius * 0.55f);
        for (int i = 0; i <= 10; ++i)
        {
            float a = Utility::degToRad(180.0f + static_cast<float>(i) * 18.0f);
            glVertex2f(ex + std::cos(a) * 10.0f, -radius * 0.55f + std::sin(a) * 22.0f * flick);
        }
        glEnd();
    }

    // --- Twin swept wing-arms with cannon pods ---
    glColor3f(0.28f, 0.08f, 0.38f);
    glBegin(GL_POLYGON);
    glVertex2f(-radius * 0.5f, radius * 0.25f);
    glVertex2f(-radius * 1.7f, -radius * 0.1f);
    glVertex2f(-radius * 1.55f, -radius * 0.45f);
    glVertex2f(-radius * 0.4f, -radius * 0.15f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(radius * 0.5f, radius * 0.25f);
    glVertex2f(radius * 1.7f, -radius * 0.1f);
    glVertex2f(radius * 1.55f, -radius * 0.45f);
    glVertex2f(radius * 0.4f, -radius * 0.15f);
    glEnd();

    // Cannon pods at the wingtips
    glColor3f(0.15f, 0.15f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(-radius * 1.7f, -radius * 0.1f);
    glVertex2f(-radius * 1.45f, -radius * 0.15f);
    glVertex2f(-radius * 1.45f, -radius * 0.35f);
    glVertex2f(-radius * 1.7f, -radius * 0.3f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(radius * 1.7f, -radius * 0.1f);
    glVertex2f(radius * 1.45f, -radius * 0.15f);
    glVertex2f(radius * 1.45f, -radius * 0.35f);
    glVertex2f(radius * 1.7f, -radius * 0.3f);
    glEnd();

    // --- Main hull: angular, segmented capital-ship silhouette ---
    glColor3f(0.32f, 0.1f, 0.42f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, radius * 1.0f);                 // bow tip
    glVertex2f(-radius * 0.5f, radius * 0.55f);
    glVertex2f(-radius * 0.62f, -radius * 0.1f);
    glVertex2f(-radius * 0.45f, -radius * 0.6f);
    glVertex2f(radius * 0.45f, -radius * 0.6f);
    glVertex2f(radius * 0.62f, -radius * 0.1f);
    glVertex2f(radius * 0.5f, radius * 0.55f);
    glEnd();

    // Hull panel shading
    glColor3f(0.22f, 0.06f, 0.32f);
    glBegin(GL_POLYGON);
    glVertex2f(-radius * 0.35f, -radius * 0.6f);
    glVertex2f(radius * 0.35f, -radius * 0.6f);
    glVertex2f(radius * 0.3f, -radius * 0.15f);
    glVertex2f(-radius * 0.3f, -radius * 0.15f);
    glEnd();

    // Bow ridge highlight
    glColor3f(0.5f, 0.2f, 0.6f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, radius * 1.0f);
    glVertex2f(-radius * 0.15f, radius * 0.5f);
    glVertex2f(radius * 0.15f, radius * 0.5f);
    glEnd();

    // Armor plates — visually break off / darken as damage accumulates
    // (armorPlatesLost goes 0..3), a non-numeric damage readout.
    if (armorPlatesLost < 1)
    {
        glColor3f(0.4f, 0.15f, 0.5f);
        glBegin(GL_QUADS);
        glVertex2f(-radius * 0.55f, radius * 0.3f);
        glVertex2f(-radius * 0.4f, radius * 0.3f);
        glVertex2f(-radius * 0.4f, radius * 0.0f);
        glVertex2f(-radius * 0.55f, radius * 0.0f);
        glEnd();
    }
    if (armorPlatesLost < 2)
    {
        glColor3f(0.4f, 0.15f, 0.5f);
        glBegin(GL_QUADS);
        glVertex2f(radius * 0.4f, radius * 0.3f);
        glVertex2f(radius * 0.55f, radius * 0.3f);
        glVertex2f(radius * 0.55f, radius * 0.0f);
        glVertex2f(radius * 0.4f, radius * 0.0f);
        glEnd();
    }
    if (armorPlatesLost < 3)
    {
        glColor3f(0.4f, 0.15f, 0.5f);
        glBegin(GL_QUADS);
        glVertex2f(-radius * 0.12f, -radius * 0.05f);
        glVertex2f(radius * 0.12f, -radius * 0.05f);
        glVertex2f(radius * 0.12f, -radius * 0.3f);
        glVertex2f(-radius * 0.12f, -radius * 0.3f);
        glEnd();
    }

    // Exposed damaged sections show as dark scorched gaps once plates are gone.
    for (int p = 0; p < armorPlatesLost; ++p)
    {
        float px = (p == 0) ? -radius * 0.47f : (p == 1 ? radius * 0.47f : 0.0f);
        float py = (p == 2) ? -radius * 0.17f : radius * 0.15f;
        glColor4f(0.05f, 0.05f, 0.05f, 0.85f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(px, py);
        for (int i = 0; i <= 8; ++i)
        {
            float a = Utility::degToRad(static_cast<float>(i) * 45.0f);
            glVertex2f(px + std::cos(a) * radius * 0.12f, py + std::sin(a) * radius * 0.12f);
        }
        glEnd();

        // Flickering internal sparks in the breach
        float spark = 0.5f + 0.5f * std::sin(bobTimer * 12.0f + p * 2.1f);
        glColor4f(1.0f, 0.7f, 0.2f, spark);
        glBegin(GL_TRIANGLE_FAN);
        for (int i = 0; i <= 6; ++i)
        {
            float a = Utility::degToRad(static_cast<float>(i) * 60.0f);
            glVertex2f(px + std::cos(a) * 2.5f, py + std::sin(a) * 2.5f);
        }
        glEnd();
    }

    // --- Central core / "eye" — glows brighter and pulses faster as the
    //     boss weakens, the single clearest visual health indicator ---
    float coreIntensity = 1.3f - hp; // brighter as hp drops
    float corePulse = 0.7f + 0.3f * std::sin(bobTimer * (4.0f + (1.0f - hp) * 10.0f));
    glColor3f(std::min(1.0f, 0.7f + coreIntensity * 0.5f), 0.15f, 0.25f);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 16; ++i)
    {
        float a = Utility::degToRad(static_cast<float>(i) * 22.5f);
        glVertex2f(std::cos(a) * radius * 0.28f * corePulse, std::sin(a) * radius * 0.28f * corePulse);
    }
    glEnd();
    glColor4f(1.0f, 0.85f, 0.3f, 0.8f);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 10; ++i)
    {
        float a = Utility::degToRad(static_cast<float>(i) * 36.0f);
        glVertex2f(std::cos(a) * radius * 0.12f * corePulse, std::sin(a) * radius * 0.12f * corePulse);
    }
    glEnd();

    glPopMatrix();

    // Entrance warning text instead of a health bar — reads as "incoming
    // threat" rather than a UI element tracking a number.
    if (phase == BossAttackPhase::ENTRANCE)
    {
        glColor3f(1.0f, 0.2f, 0.2f);
        const char* warning = "! WARNING - HOSTILE CAPITAL SHIP DETECTED !";
        int textWidth = 0;
        for (const char* c = warning; *c; ++c)
            textWidth += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, *c);
        glRasterPos2f(WORLD_WIDTH * 0.5f - textWidth * 0.5f, WORLD_HEIGHT - 40.0f);
        for (const char* c = warning; *c; ++c)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}
