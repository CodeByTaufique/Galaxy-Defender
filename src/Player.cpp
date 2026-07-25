#include "Player.h"
#include <algorithm>
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

static const float WORLD_WIDTH = 800.0f;
static const float WORLD_HEIGHT = 600.0f;

Player::Player()
{
    reset();
}

void Player::reset()
{
    position = Vec2(WORLD_WIDTH * 0.5f, 80.0f);
    moveDir = Vec2(0.0f, 0.0f);
    speed = 320.0f;
    radius = 16.0f;

    maxHealth = 100;
    health = maxHealth;
    lives = 3;
    energy = 100;
    score = 0;

    shootRequested = false;
    baseFireRate = 0.22f;
    fireCooldown = Cooldown(0.0f);

    shieldTime = 0.0f;
    rapidFireTime = 0.0f;
    doubleDamageTime = 0.0f;
    invulnerabilityTime = 0.0f;

    bullets.clear();
}

void Player::setMoveDirection(float dx, float dy)
{
    moveDir = Vec2(dx, dy);
}

void Player::requestShoot()
{
    shootRequested = true;
}

void Player::activateShield()
{
    grantShield(5.0f);
}

void Player::grantRapidFire(float duration) { rapidFireTime = duration; }
void Player::grantDoubleDamage(float duration) { doubleDamageTime = duration; }
void Player::grantShield(float duration) { shieldTime = duration; }
void Player::grantExtraLife() { lives++; }

void Player::takeDamage(int amount)
{
    if (invulnerabilityTime > 0.0f) return;
    if (shieldTime > 0.0f)
    {
        // Shield absorbs the hit entirely.
        shieldTime = 0.0f;
        invulnerabilityTime = 0.5f;
        return;
    }

    health -= amount;
    invulnerabilityTime = 1.0f;

    if (health <= 0)
    {
        health = 0;
        lives--;
        if (lives > 0)
        {
            health = maxHealth;
            invulnerabilityTime = 2.0f;
        }
    }
}

void Player::heal(int amount)
{
    health += amount;
    if (health > maxHealth) health = maxHealth;
}

void Player::fireBullet()
{
    float damageMultiplier = (doubleDamageTime > 0.0f) ? 2.0f : 1.0f;
    int damage = static_cast<int>(10 * damageMultiplier);

    Vec2 bulletPos = position + Vec2(0.0f, radius);
    Vec2 bulletVel = Vec2(0.0f, 520.0f);
    bullets.emplace_back(bulletPos, bulletVel, damage, BulletOwner::PLAYER,
                          0.3f, 1.0f, 1.0f);

    // Rapid fire adds two angled side shots for a stronger spread.
    if (rapidFireTime > 0.0f)
    {
        Vec2 leftVel = Vec2(-120.0f, 480.0f);
        Vec2 rightVel = Vec2(120.0f, 480.0f);
        bullets.emplace_back(bulletPos, leftVel, damage, BulletOwner::PLAYER,
                              1.0f, 0.8f, 0.2f);
        bullets.emplace_back(bulletPos, rightVel, damage, BulletOwner::PLAYER,
                              1.0f, 0.8f, 0.2f);
    }
}

void Player::update(float dt)
{
    // Movement
    Vec2 delta = moveDir.normalized() * speed * dt;
    position += delta;

    position.x = Utility::clamp(position.x, radius, WORLD_WIDTH - radius);
    position.y = Utility::clamp(position.y, radius, WORLD_HEIGHT * 0.6f);

    // Timers
    fireCooldown.update(dt);
    if (shieldTime > 0.0f) shieldTime -= dt;
    if (rapidFireTime > 0.0f) rapidFireTime -= dt;
    if (doubleDamageTime > 0.0f) doubleDamageTime -= dt;
    if (invulnerabilityTime > 0.0f) invulnerabilityTime -= dt;

    // Shooting
    float fireRate = (rapidFireTime > 0.0f) ? baseFireRate * 0.45f : baseFireRate;
    if (shootRequested && fireCooldown.isReady())
    {
        fireBullet();
        fireCooldown.start(fireRate);
    }
    shootRequested = false;

    // Bullets
    for (auto& b : bullets) b.update(dt);
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
                        [](const Bullet& b) { return !b.isAlive(); }),
        bullets.end());
}

void Player::draw() const
{
    for (const auto& b : bullets) b.draw();

    // Blink while invulnerable
    if (invulnerabilityTime > 0.0f && std::fmod(invulnerabilityTime, 0.2f) > 0.1f)
        return;

    static float engineFlicker = 0.0f;
    engineFlicker += 0.35f;
    float flick = 0.85f + 0.15f * std::sin(engineFlicker * 6.0f);

    glPushMatrix();
    glTranslatef(position.x, position.y, 0.0f);

    float healthPct = static_cast<float>(health) / static_cast<float>(maxHealth);

    // --- Twin engine exhaust plumes (flicker with a fake "engine noise") ---
    for (int side = -1; side <= 1; side += 2)
    {
        float ex = side * radius * 0.42f;
        glColor4f(0.3f, 0.65f * flick, 1.0f, 0.9f);
        glBegin(GL_TRIANGLES);
        glVertex2f(ex - 3.0f, -radius * 0.55f);
        glVertex2f(ex + 3.0f, -radius * 0.55f);
        glVertex2f(ex, -radius * 0.55f - 16.0f * flick);
        glEnd();

        glColor4f(1.0f, 0.9f, 0.6f, 0.8f);
        glBegin(GL_TRIANGLES);
        glVertex2f(ex - 1.4f, -radius * 0.55f);
        glVertex2f(ex + 1.4f, -radius * 0.55f);
        glVertex2f(ex, -radius * 0.55f - 8.0f * flick);
        glEnd();
    }

    // Smoke trail when badly damaged, sells "realism" via visible wear
    // instead of a numeric health bar.
    if (healthPct < 0.4f)
    {
        float smokeAlpha = (0.4f - healthPct) * 1.5f;
        glColor4f(0.25f, 0.25f, 0.25f, smokeAlpha);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(-radius * 0.3f, -radius * 0.3f);
        for (int i = 0; i <= 10; ++i)
        {
            float t = static_cast<float>(i) / 10.0f;
            glVertex2f(-radius * 0.3f + std::sin(engineFlicker + t * 5.0f) * 6.0f * t,
                       -radius * 0.3f - 22.0f * t);
        }
        glEnd();
    }

    // --- Rear stabilizer fins ---
    glColor3f(0.12f, 0.35f, 0.55f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-radius * 0.5f, -radius * 0.1f);
    glVertex2f(-radius * 0.95f, -radius * 0.55f);
    glVertex2f(-radius * 0.35f, -radius * 0.55f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(radius * 0.5f, -radius * 0.1f);
    glVertex2f(radius * 0.95f, -radius * 0.55f);
    glVertex2f(radius * 0.35f, -radius * 0.55f);
    glEnd();

    // --- Main swept wings ---
    glColor3f(0.16f, 0.5f, 0.78f);
    glBegin(GL_POLYGON);
    glVertex2f(-radius * 0.25f, radius * 0.15f);
    glVertex2f(-radius * 1.15f, -radius * 0.25f);
    glVertex2f(-radius * 0.95f, -radius * 0.5f);
    glVertex2f(-radius * 0.2f, -radius * 0.05f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(radius * 0.25f, radius * 0.15f);
    glVertex2f(radius * 1.15f, -radius * 0.25f);
    glVertex2f(radius * 0.95f, -radius * 0.5f);
    glVertex2f(radius * 0.2f, -radius * 0.05f);
    glEnd();

    // Wingtip nav lights (subtle realism detail)
    glColor3f(1.0f, 0.15f, 0.15f);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 6; ++i)
    {
        float a = Utility::degToRad(static_cast<float>(i) * 60.0f);
        glVertex2f(-radius * 1.15f + std::cos(a) * 1.6f, -radius * 0.25f + std::sin(a) * 1.6f);
    }
    glEnd();
    glColor3f(0.15f, 1.0f, 0.25f);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 6; ++i)
    {
        float a = Utility::degToRad(static_cast<float>(i) * 60.0f);
        glVertex2f(radius * 1.15f + std::cos(a) * 1.6f, -radius * 0.25f + std::sin(a) * 1.6f);
    }
    glEnd();

    // --- Fuselage: tapered hull, drawn as a layered polygon for a real
    //     jet-like silhouette instead of a flat triangle ---
    glColor3f(0.22f, 0.72f, 0.95f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, radius * 1.05f);              // nose tip
    glVertex2f(-radius * 0.22f, radius * 0.6f);
    glVertex2f(-radius * 0.32f, -radius * 0.1f);
    glVertex2f(-radius * 0.22f, -radius * 0.5f);
    glVertex2f(radius * 0.22f, -radius * 0.5f);
    glVertex2f(radius * 0.32f, -radius * 0.1f);
    glVertex2f(radius * 0.22f, radius * 0.6f);
    glEnd();

    // Hull panel-line shading (darker underside strip for depth)
    glColor3f(0.14f, 0.45f, 0.65f);
    glBegin(GL_POLYGON);
    glVertex2f(-radius * 0.18f, -radius * 0.5f);
    glVertex2f(radius * 0.18f, -radius * 0.5f);
    glVertex2f(radius * 0.14f, -radius * 0.1f);
    glVertex2f(-radius * 0.14f, -radius * 0.1f);
    glEnd();

    // Nose cone highlight
    glColor3f(0.75f, 0.95f, 1.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, radius * 1.05f);
    glVertex2f(-radius * 0.1f, radius * 0.65f);
    glVertex2f(radius * 0.1f, radius * 0.65f);
    glEnd();

    // --- Cockpit canopy ---
    glColor3f(0.05f, 0.1f, 0.15f);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 12; ++i)
    {
        float angle = Utility::degToRad(static_cast<float>(i) * 30.0f);
        glVertex2f(std::cos(angle) * radius * 0.16f,
                   radius * 0.35f + std::sin(angle) * radius * 0.22f);
    }
    glEnd();
    glColor4f(0.6f, 0.85f, 1.0f, 0.7f);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 8; ++i)
    {
        float angle = Utility::degToRad(static_cast<float>(i) * 45.0f);
        glVertex2f(std::cos(angle) * radius * 0.08f,
                   radius * 0.42f + std::sin(angle) * radius * 0.1f);
    }
    glEnd();

    // Battle-damage scorch marks appear as health drops, another
    // non-numeric way to communicate condition.
    if (healthPct < 0.7f)
    {
        glColor4f(0.1f, 0.1f, 0.1f, 0.6f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(radius * 0.15f, radius * 0.2f);
        for (int i = 0; i <= 8; ++i)
        {
            float a = Utility::degToRad(static_cast<float>(i) * 45.0f);
            glVertex2f(radius * 0.15f + std::cos(a) * 4.0f, radius * 0.2f + std::sin(a) * 4.0f);
        }
        glEnd();
    }

    // Shield bubble
    if (shieldTime > 0.0f)
    {
        glColor4f(0.3f, 0.7f, 1.0f, 0.3f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0f, 0.0f);
        for (int i = 0; i <= 32; ++i)
        {
            float angle = Utility::degToRad(static_cast<float>(i) * 11.25f);
            glVertex2f(std::cos(angle) * (radius + 10.0f), std::sin(angle) * (radius + 10.0f));
        }
        glEnd();
        glColor4f(0.6f, 0.9f, 1.0f, 0.6f);
        glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 32; ++i)
        {
            float angle = Utility::degToRad(static_cast<float>(i) * 11.25f);
            glVertex2f(std::cos(angle) * (radius + 10.0f), std::sin(angle) * (radius + 10.0f));
        }
        glEnd();
    }

    glPopMatrix();
}
