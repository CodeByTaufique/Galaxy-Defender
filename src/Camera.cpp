#include "Camera.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

Camera::Camera()
    : position(0.0f, 0.0f), zoom(1.0f), shakeIntensity(0.0f), shakeTimeRemaining(0.0f)
{
}

void Camera::shake(float intensity, float duration)
{
    shakeIntensity = intensity;
    shakeTimeRemaining = duration;
}

void Camera::update(float dt)
{
    if (shakeTimeRemaining > 0.0f)
        shakeTimeRemaining -= dt;
}

void Camera::apply() const
{
    // STUB: not called yet by Game.cpp (fixed projection is used instead).
    // When enabled, this would do something like:
    //
    //   float ox = shakeTimeRemaining > 0.0f ? Utility::randomFloat(-shakeIntensity, shakeIntensity) : 0.0f;
    //   float oy = shakeTimeRemaining > 0.0f ? Utility::randomFloat(-shakeIntensity, shakeIntensity) : 0.0f;
    //   glTranslatef(-position.x + ox, -position.y + oy, 0.0f);
    //   glScalef(zoom, zoom, 1.0f);
}
