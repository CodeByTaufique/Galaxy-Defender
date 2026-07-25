#pragma once
#include "Utility.h"

// ---------------------------------------------------------------------------
// Asteroid.h
// Drifting rock hazard. Rotates as it falls; splits are not implemented in
// this first pass but the hook (takeDamage/isAlive) is ready for it.
// ---------------------------------------------------------------------------

class Asteroid
{
public:
    Asteroid(Vec2 position, float size);

    void update(float dt);
    void draw() const;

    bool isAlive() const { return alive; }
    void takeDamage(int amount);

    Vec2 getPosition() const { return position; }
    float getRadius() const { return radius; }
    int getScoreValue() const { return scoreValue; }
    int getContactDamage() const { return contactDamage; }

private:
    Vec2 position;
    Vec2 velocity;
    float rotation;
    float rotationSpeed;
    float radius;
    int health;
    int scoreValue;
    int contactDamage;
    bool alive;

    // Simple jagged silhouette, generated once per asteroid.
    static const int VERTEX_COUNT = 9;
    float vertexOffsets[VERTEX_COUNT];
};
