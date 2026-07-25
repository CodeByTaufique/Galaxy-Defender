#pragma once
#include "Utility.h"

// ---------------------------------------------------------------------------
// Collision.h
// Static helper functions for circle-circle collision detection. All game
// entities expose a position + radius, so a single circle test covers every
// pair (Bullet-Enemy, Enemy-Player, PowerUp-Player, Asteroid-Bullet, etc).
// ---------------------------------------------------------------------------

namespace Collision
{
    inline bool circleCircle(Vec2 posA, float radiusA, Vec2 posB, float radiusB)
    {
        float distSq = (posA.x - posB.x) * (posA.x - posB.x) +
                        (posA.y - posB.y) * (posA.y - posB.y);
        float radiusSum = radiusA + radiusB;
        return distSq <= (radiusSum * radiusSum);
    }

    // Beam test used for the boss laser: checks if a circle overlaps a
    // vertical strip [beamX - halfWidth, beamX + halfWidth].
    inline bool circleVerticalBeam(Vec2 pos, float radius, float beamX, float halfWidth)
    {
        return std::abs(pos.x - beamX) <= (halfWidth + radius);
    }
}
