#include "Explosion.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

Explosion::Explosion(Vec2 pos, float maxR)
    : position(pos), maxRadius(maxR), timer(0.0f), duration(0.5f)
{
}

void Explosion::update(float dt)
{
    timer += dt;
}

void Explosion::draw() const
{
    float t = Utility::clamp(timer / duration, 0.0f, 1.0f);
    float radius = maxRadius * (0.3f + 0.7f * t);
    float alpha = 1.0f - t;

    glPushMatrix();
    glTranslatef(position.x, position.y, 0.0f);

    // Outer ring (orange, fading)
    glColor4f(1.0f, 0.5f, 0.1f, alpha);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 16; ++i)
    {
        float angle = Utility::degToRad(static_cast<float>(i) * 22.5f);
        glVertex2f(std::cos(angle) * radius, std::sin(angle) * radius);
    }
    glEnd();

    // Inner core (bright yellow-white, fades faster)
    float innerAlpha = Utility::clamp(1.0f - t * 1.8f, 0.0f, 1.0f);
    glColor4f(1.0f, 1.0f, 0.6f, innerAlpha);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 12; ++i)
    {
        float angle = Utility::degToRad(static_cast<float>(i) * 30.0f);
        glVertex2f(std::cos(angle) * radius * 0.5f, std::sin(angle) * radius * 0.5f);
    }
    glEnd();

    glPopMatrix();
}
