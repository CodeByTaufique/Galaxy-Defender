#pragma once
#include "Utility.h"

// ---------------------------------------------------------------------------
// Camera.h
// STUB: the current game uses a fixed orthographic projection set up
// directly in Game.cpp (0..800 x, 0..600 y), so no camera transform is
// applied yet. This class is ready for screen shake, zoom, or scrolling
// effects later — call apply() right after glLoadIdentity() in render().
// ---------------------------------------------------------------------------

class Camera
{
public:
    Camera();

    void update(float dt);
    void apply() const; // would call glTranslatef/glScalef based on state

    void shake(float intensity, float duration);
    void setPosition(Vec2 pos) { position = pos; }
    Vec2 getPosition() const { return position; }

private:
    Vec2 position;
    float zoom;

    float shakeIntensity;
    float shakeTimeRemaining;
};
