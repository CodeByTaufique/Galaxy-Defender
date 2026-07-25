#include "Timer.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

Timer::Timer()
    : lastMillis(glutGet(GLUT_ELAPSED_TIME)), elapsedTotal(0.0f)
{
}

float Timer::tick()
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = static_cast<float>(now - lastMillis) / 1000.0f;
    lastMillis = now;

    // Guard against huge spikes (e.g. window drag stalls) so physics
    // doesn't take a giant leap.
    if (dt > 0.1f) dt = 0.1f;

    elapsedTotal += dt;
    return dt;
}

Cooldown::Cooldown(float durationSeconds)
    : remaining(0.0f)
{
    (void)durationSeconds;
}

void Cooldown::start(float durationSeconds)
{
    remaining = durationSeconds;
}

void Cooldown::update(float dt)
{
    if (remaining > 0.0f)
        remaining -= dt;
}
