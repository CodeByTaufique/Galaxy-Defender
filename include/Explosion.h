#pragma once
#include "Utility.h"

// ---------------------------------------------------------------------------
// Explosion.h
// Short-lived animated burst drawn as an expanding, fading ring cluster.
// Purely visual — spawned by Game.cpp whenever something dies.
// ---------------------------------------------------------------------------

class Explosion
{
public:
    Explosion(Vec2 position, float maxRadius);

    void update(float dt);
    void draw() const;

    bool isFinished() const { return timer >= duration; }

private:
    Vec2 position;
    float maxRadius;
    float timer;
    float duration;
};
