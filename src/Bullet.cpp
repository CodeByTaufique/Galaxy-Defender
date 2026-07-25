#include "Bullet.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

// World bounds used to cull off-screen bullets. Kept in sync with Game.cpp's
// orthographic projection (0..800 x, 0..600 y).
static const float WORLD_WIDTH = 800.0f;
static const float WORLD_HEIGHT = 600.0f;

Bullet::Bullet(Vec2 pos, Vec2 vel, int dmg, BulletOwner own,
               float r, float g, float b)
    : position(pos), velocity(vel), damage(dmg), owner(own),
      radius(4.0f), alive(true), colorR(r), colorG(g), colorB(b)
{
}

void Bullet::update(float dt)
{
    position += velocity * dt;

    if (position.x < -20 || position.x > WORLD_WIDTH + 20 ||
        position.y < -20 || position.y > WORLD_HEIGHT + 20)
    {
        alive = false;
    }
}

void Bullet::draw() const
{
    glPushMatrix();
    glTranslatef(position.x, position.y, 0.0f);
    glColor3f(colorR, colorG, colorB);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 12; ++i)
    {
        float angle = Utility::degToRad(static_cast<float>(i) * 30.0f);
        glVertex2f(std::cos(angle) * radius, std::sin(angle) * radius);
    }
    glEnd();

    // Small glow trail
    glColor4f(colorR, colorG, colorB, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(-radius * 0.5f, -radius * 2.5f);
    glVertex2f(radius * 0.5f, -radius * 2.5f);
    glVertex2f(radius * 0.5f, 0.0f);
    glVertex2f(-radius * 0.5f, 0.0f);
    glEnd();

    glPopMatrix();
}
