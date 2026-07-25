#include "PowerUp.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

PowerUp::PowerUp(Vec2 pos, PowerUpType t)
    : position(pos), type(t), radius(11.0f), alive(true), bobTimer(0.0f),
      baseY_velocity(-70.0f)
{
}

void PowerUp::update(float dt)
{
    bobTimer += dt;
    position.y += baseY_velocity * dt;
    if (position.y < -30.0f) alive = false;
}

// Returns an (r,g,b) color per power-up type for a consistent visual language.
static void colorForType(PowerUpType type, float& r, float& g, float& b)
{
    switch (type)
    {
        case PowerUpType::HEALTH:        r = 0.2f; g = 1.0f; b = 0.3f; break;
        case PowerUpType::SHIELD:        r = 0.2f; g = 0.6f; b = 1.0f; break;
        case PowerUpType::DOUBLE_DAMAGE: r = 1.0f; g = 0.2f; b = 0.2f; break;
        case PowerUpType::RAPID_FIRE:    r = 1.0f; g = 0.85f; b = 0.1f; break;
        case PowerUpType::BOMB:          r = 1.0f; g = 0.4f; b = 0.0f; break;
        case PowerUpType::ENERGY:        r = 0.6f; g = 0.2f; b = 1.0f; break;
        case PowerUpType::EXTRA_LIFE:    r = 1.0f; g = 0.6f; b = 0.8f; break;
    }
}

void PowerUp::draw() const
{
    float r, g, b;
    colorForType(type, r, g, b);

    float bob = std::sin(bobTimer * 4.0f) * 3.0f;

    glPushMatrix();
    glTranslatef(position.x, position.y + bob, 0.0f);
    glRotatef(bobTimer * 60.0f, 0.0f, 0.0f, 1.0f);

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(-radius, -radius);
    glVertex2f(radius, -radius);
    glVertex2f(radius, radius);
    glVertex2f(-radius, radius);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-radius, -radius);
    glVertex2f(radius, -radius);
    glVertex2f(radius, radius);
    glVertex2f(-radius, radius);
    glEnd();

    glPopMatrix();
}
