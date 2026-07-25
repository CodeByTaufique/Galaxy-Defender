#include "Asteroid.h"
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

Asteroid::Asteroid(Vec2 pos, float size)
    : position(pos), rotation(0.0f), radius(size), alive(true)
{
    velocity = Vec2(Utility::randomFloat(-25.0f, 25.0f), Utility::randomFloat(-70.0f, -40.0f));
    rotationSpeed = Utility::randomFloat(-90.0f, 90.0f);
    health = static_cast<int>(size * 1.5f);
    scoreValue = static_cast<int>(size);
    contactDamage = static_cast<int>(size * 0.8f);

    for (int i = 0; i < VERTEX_COUNT; ++i)
        vertexOffsets[i] = Utility::randomFloat(0.75f, 1.15f);
}

void Asteroid::takeDamage(int amount)
{
    health -= amount;
    if (health <= 0) alive = false;
}

void Asteroid::update(float dt)
{
    position += velocity * dt;
    rotation += rotationSpeed * dt;

    if (position.y < -60.0f) alive = false;
}

void Asteroid::draw() const
{
    glPushMatrix();
    glTranslatef(position.x, position.y, 0.0f);
    glRotatef(rotation, 0.0f, 0.0f, 1.0f);

    glColor3f(0.55f, 0.45f, 0.35f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= VERTEX_COUNT; ++i)
    {
        int idx = i % VERTEX_COUNT;
        float angle = Utility::degToRad(360.0f * static_cast<float>(idx) / VERTEX_COUNT);
        float r = radius * vertexOffsets[idx];
        glVertex2f(std::cos(angle) * r, std::sin(angle) * r);
    }
    glEnd();

    glColor3f(0.35f, 0.28f, 0.2f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < VERTEX_COUNT; ++i)
    {
        float angle = Utility::degToRad(360.0f * static_cast<float>(i) / VERTEX_COUNT);
        float r = radius * vertexOffsets[i];
        glVertex2f(std::cos(angle) * r, std::sin(angle) * r);
    }
    glEnd();

    glPopMatrix();
}
