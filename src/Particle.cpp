#include "Particle.h"
#include <algorithm>
#include <cmath>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

void ParticleSystem::spawnBurst(Vec2 position, int count, float speedMin, float speedMax,
                                 float r, float g, float b, float life)
{
    for (int i = 0; i < count; ++i)
    {
        float angle = Utility::degToRad(Utility::randomFloat(0.0f, 360.0f));
        float speed = Utility::randomFloat(speedMin, speedMax);

        Particle p;
        p.position = position;
        p.velocity = Vec2(std::cos(angle) * speed, std::sin(angle) * speed);
        p.maxLife = life;
        p.life = life;
        p.size = Utility::randomFloat(2.0f, 4.0f);
        p.r = r; p.g = g; p.b = b;
        particles.push_back(p);
    }
}

void ParticleSystem::spawnStarField(int count, float worldWidth, float worldHeight)
{
    for (int i = 0; i < count; ++i)
    {
        Particle p;
        p.position = Vec2(Utility::randomFloat(0.0f, worldWidth),
                           Utility::randomFloat(0.0f, worldHeight));
        p.velocity = Vec2(0.0f, Utility::randomFloat(-40.0f, -10.0f));
        p.maxLife = 999999.0f; // stars persist; recycled by wrap-around, not death
        p.life = p.maxLife;
        p.size = Utility::randomFloat(1.0f, 2.5f);
        p.r = p.g = p.b = Utility::randomFloat(0.6f, 1.0f);
        particles.push_back(p);
    }
}

void ParticleSystem::update(float dt)
{
    for (auto& p : particles)
    {
        p.position += p.velocity * dt;
        p.life -= dt;

        // Stars wrap around vertically instead of dying.
        if (p.maxLife > 1000.0f)
        {
            if (p.position.y < 0.0f)
            {
                p.position.y = 600.0f;
                p.position.x = Utility::randomFloat(0.0f, 800.0f);
            }
        }
    }

    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
                        [](const Particle& p) { return p.life <= 0.0f; }),
        particles.end());
}

void ParticleSystem::draw() const
{
    glBegin(GL_QUADS);
    for (const auto& p : particles)
    {
        float alpha = (p.maxLife > 1000.0f) ? 1.0f : Utility::clamp(p.life / p.maxLife, 0.0f, 1.0f);
        glColor4f(p.r, p.g, p.b, alpha);

        float s = p.size;
        glVertex2f(p.position.x - s, p.position.y - s);
        glVertex2f(p.position.x + s, p.position.y - s);
        glVertex2f(p.position.x + s, p.position.y + s);
        glVertex2f(p.position.x - s, p.position.y + s);
    }
    glEnd();
}
