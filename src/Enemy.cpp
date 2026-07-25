#include "Enemy.h"
#include <algorithm>
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

Enemy::Enemy(Vec2 pos, EnemyType t)
    : position(pos), velocity(0.0f, -60.0f), type(t), alive(true),
      sineTimer(0.0f), baseX(pos.x)
{
    switch (type)
    {
        case EnemyType::DRONE:
            maxHealth = 15;
            contactDamage = 10;
            scoreValue = 50;
            radius = 12.0f;
            velocity = Vec2(0.0f, -110.0f);
            sineAmplitude = 60.0f;
            sineFrequency = 2.2f;
            break;
        case EnemyType::FIGHTER:
            maxHealth = 30;
            contactDamage = 15;
            scoreValue = 100;
            radius = 16.0f;
            velocity = Vec2(0.0f, -70.0f);
            sineAmplitude = 30.0f;
            sineFrequency = 1.2f;
            break;
        case EnemyType::GUNSHIP:
            maxHealth = 60;
            contactDamage = 20;
            scoreValue = 200;
            radius = 22.0f;
            velocity = Vec2(0.0f, -40.0f);
            sineAmplitude = 15.0f;
            sineFrequency = 0.8f;
            break;
    }
    health = maxHealth;
    fireCooldown.start(Utility::randomFloat(0.5f, 2.0f));
}

void Enemy::takeDamage(int amount)
{
    health -= amount;
    if (health <= 0) alive = false;
}

void Enemy::fireAt(Vec2 playerPosition)
{
    if (type == EnemyType::DRONE) return; // drones ram instead of shooting

    Vec2 dir = (playerPosition - position).normalized();
    Vec2 vel = dir * 260.0f;
    bullets.emplace_back(position, vel, contactDamage / 2 + 5, BulletOwner::ENEMY,
                          1.0f, 0.3f, 0.3f);
}

void Enemy::update(float dt, Vec2 playerPosition)
{
    sineTimer += dt;
    position.y += velocity.y * dt;
    position.x = baseX + std::sin(sineTimer * sineFrequency) * sineAmplitude;

    fireCooldown.update(dt);
    if (fireCooldown.isReady())
    {
        fireAt(playerPosition);
        float rate = (type == EnemyType::GUNSHIP) ? 1.1f : 1.8f;
        fireCooldown.start(Utility::randomFloat(rate * 0.7f, rate * 1.3f));
    }

    for (auto& b : bullets) b.update(dt);
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
                        [](const Bullet& b) { return !b.isAlive(); }),
        bullets.end());

    if (position.y < -40.0f) alive = false;
}

void Enemy::draw() const
{
    for (const auto& b : bullets) b.draw();

    glPushMatrix();
    glTranslatef(position.x, position.y, 0.0f);
    // Enemies fly nose-down toward the player, so flip them to face south.
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    float healthPct = static_cast<float>(health) / static_cast<float>(maxHealth);

    switch (type)
    {
        case EnemyType::DRONE:
        {
            // Small, angular scout — sharp diamond hull with a single eye-lens.
            glColor3f(0.75f, 0.18f, 0.18f);
            glBegin(GL_POLYGON);
            glVertex2f(0.0f, radius);
            glVertex2f(radius * 0.55f, radius * 0.1f);
            glVertex2f(0.0f, -radius * 0.7f);
            glVertex2f(-radius * 0.55f, radius * 0.1f);
            glEnd();

            glColor3f(0.45f, 0.1f, 0.1f);
            glBegin(GL_TRIANGLES);
            glVertex2f(-radius * 0.55f, radius * 0.1f);
            glVertex2f(-radius * 0.9f, -radius * 0.2f);
            glVertex2f(-radius * 0.3f, -radius * 0.35f);
            glEnd();
            glBegin(GL_TRIANGLES);
            glVertex2f(radius * 0.55f, radius * 0.1f);
            glVertex2f(radius * 0.9f, -radius * 0.2f);
            glVertex2f(radius * 0.3f, -radius * 0.35f);
            glEnd();

            glColor3f(1.0f, 0.85f, 0.2f);
            glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 8; ++i)
            {
                float a = Utility::degToRad(static_cast<float>(i) * 45.0f);
                glVertex2f(std::cos(a) * radius * 0.2f, radius * 0.15f + std::sin(a) * radius * 0.2f);
            }
            glEnd();
            break;
        }

        case EnemyType::FIGHTER:
        {
            // Insectoid mid-tier fighter: wide swept wings, twin tail spikes.
            glColor3f(0.55f, 0.12f, 0.4f);
            glBegin(GL_POLYGON);
            glVertex2f(0.0f, radius * 0.95f);
            glVertex2f(-radius * 0.2f, radius * 0.4f);
            glVertex2f(-radius * 0.3f, -radius * 0.3f);
            glVertex2f(radius * 0.3f, -radius * 0.3f);
            glVertex2f(radius * 0.2f, radius * 0.4f);
            glEnd();

            glColor3f(0.4f, 0.08f, 0.3f);
            glBegin(GL_POLYGON);
            glVertex2f(-radius * 0.25f, radius * 0.1f);
            glVertex2f(-radius * 1.1f, -radius * 0.15f);
            glVertex2f(-radius * 0.9f, -radius * 0.45f);
            glVertex2f(-radius * 0.2f, -radius * 0.2f);
            glEnd();
            glBegin(GL_POLYGON);
            glVertex2f(radius * 0.25f, radius * 0.1f);
            glVertex2f(radius * 1.1f, -radius * 0.15f);
            glVertex2f(radius * 0.9f, -radius * 0.45f);
            glVertex2f(radius * 0.2f, -radius * 0.2f);
            glEnd();

            // Tail spikes
            glColor3f(0.3f, 0.06f, 0.22f);
            glBegin(GL_TRIANGLES);
            glVertex2f(-radius * 0.15f, -radius * 0.3f);
            glVertex2f(-radius * 0.05f, -radius * 0.75f);
            glVertex2f(radius * 0.05f, -radius * 0.3f);
            glEnd();

            glColor3f(1.0f, 0.3f, 0.6f);
            glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 10; ++i)
            {
                float a = Utility::degToRad(static_cast<float>(i) * 36.0f);
                glVertex2f(std::cos(a) * radius * 0.18f, radius * 0.35f + std::sin(a) * radius * 0.18f);
            }
            glEnd();
            break;
        }

        case EnemyType::GUNSHIP:
        {
            // Heavy tanky hull: blocky armored body with visible cannon pods.
            glColor3f(0.35f, 0.08f, 0.5f);
            glBegin(GL_POLYGON);
            glVertex2f(-radius * 0.5f, radius * 0.8f);
            glVertex2f(radius * 0.5f, radius * 0.8f);
            glVertex2f(radius * 0.75f, radius * 0.1f);
            glVertex2f(radius * 0.6f, -radius * 0.6f);
            glVertex2f(-radius * 0.6f, -radius * 0.6f);
            glVertex2f(-radius * 0.75f, radius * 0.1f);
            glEnd();

            // Armor plating seams
            glColor3f(0.25f, 0.05f, 0.35f);
            glBegin(GL_QUADS);
            glVertex2f(-radius * 0.6f, -radius * 0.1f);
            glVertex2f(radius * 0.6f, -radius * 0.1f);
            glVertex2f(radius * 0.55f, -radius * 0.3f);
            glVertex2f(-radius * 0.55f, -radius * 0.3f);
            glEnd();

            // Cannon pods (twin)
            glColor3f(0.15f, 0.15f, 0.18f);
            glBegin(GL_QUADS);
            glVertex2f(-radius * 0.45f, -radius * 0.3f);
            glVertex2f(-radius * 0.28f, -radius * 0.3f);
            glVertex2f(-radius * 0.28f, -radius * 0.75f);
            glVertex2f(-radius * 0.45f, -radius * 0.75f);
            glEnd();
            glBegin(GL_QUADS);
            glVertex2f(radius * 0.28f, -radius * 0.3f);
            glVertex2f(radius * 0.45f, -radius * 0.3f);
            glVertex2f(radius * 0.45f, -radius * 0.75f);
            glVertex2f(radius * 0.28f, -radius * 0.75f);
            glEnd();

            glColor3f(1.0f, 0.4f, 0.15f);
            glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 10; ++i)
            {
                float a = Utility::degToRad(static_cast<float>(i) * 36.0f);
                glVertex2f(std::cos(a) * radius * 0.22f, radius * 0.15f + std::sin(a) * radius * 0.22f);
            }
            glEnd();
            break;
        }
    }

    // Visual damage feedback replaces a numeric HP bar: cracked/scorched
    // patches appear and darken as the enemy takes more damage.
    if (healthPct < 0.6f)
    {
        float scorchAlpha = (0.6f - healthPct) * 1.4f;
        glColor4f(0.08f, 0.08f, 0.08f, scorchAlpha);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(radius * 0.1f, 0.0f);
        for (int i = 0; i <= 6; ++i)
        {
            float a = Utility::degToRad(static_cast<float>(i) * 60.0f);
            glVertex2f(radius * 0.1f + std::cos(a) * radius * 0.25f,
                       std::sin(a) * radius * 0.25f);
        }
        glEnd();
    }
    if (healthPct < 0.3f)
    {
        // Sparking hull breach — small bright flicker near the damaged patch.
        float spark = 0.5f + 0.5f * std::sin(position.x * 0.3f + position.y * 0.2f);
        glColor4f(1.0f, 0.8f, 0.3f, spark);
        glBegin(GL_TRIANGLE_FAN);
        for (int i = 0; i <= 6; ++i)
        {
            float a = Utility::degToRad(static_cast<float>(i) * 60.0f);
            glVertex2f(radius * 0.05f + std::cos(a) * 2.0f, std::sin(a) * 2.0f);
        }
        glEnd();
    }

    glPopMatrix();
}
