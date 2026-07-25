#pragma once
#include "Player.h"

// ---------------------------------------------------------------------------
// HUD.h
// Draws on-screen UI during gameplay: a non-numeric hull-condition icon,
// score, lives (as ship icons), level indicator, and shield status.
// ---------------------------------------------------------------------------

class HUD
{
public:
    void draw(const Player& player, int level) const;

private:
    void drawText(float x, float y, const char* text, void* font = nullptr) const;
    void drawBar(float x, float y, float width, float height,
                 float pct, float r, float g, float b) const;
    void drawStatusIcon(float x, float y, float healthPct) const;
};
