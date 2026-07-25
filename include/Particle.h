#pragma once
#include <vector>
#include "Utility.h"

// ---------------------------------------------------------------------------
// Particle.h
// Lightweight particle system used for engine trails, explosion debris,
// and background star dust. ParticleSystem owns and updates a pool of
// individual Particle instances.
// ---------------------------------------------------------------------------

struct Particle
{
    Vec2 position;
    Vec2 velocity;
    float life;
    float maxLife;
    float size;
    float r, g, b;
};

class ParticleSystem
{
public:
    void spawnBurst(Vec2 position, int count, float speedMin, float speedMax,
                     float r, float g, float b, float life = 0.6f);
    void spawnStarField(int count, float worldWidth, float worldHeight);

    void update(float dt);
    void draw() const;

private:
    std::vector<Particle> particles;
};
