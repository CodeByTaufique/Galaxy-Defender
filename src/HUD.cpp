#include "HUD.h"
#include <cstdio>
#include <cstring>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

void HUD::drawText(float x, float y, const char* text, void* font) const
{
    if (!font) font = GLUT_BITMAP_HELVETICA_18;

    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; ++c)
        glutBitmapCharacter(font, *c);
}

void HUD::drawBar(float x, float y, float width, float height,
                   float pct, float r, float g, float b) const
{
    pct = Utility::clamp(pct, 0.0f, 1.0f);

    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width * pct, y);
    glVertex2f(x + width * pct, y + height);
    glVertex2f(x, y + height);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void HUD::drawStatusIcon(float x, float y, float healthPct) const
{
    // A small ship-condition indicator instead of a numeric HP bar: a
    // hull-shaped icon that shifts from green -> yellow -> red and cracks
    // visually as condition worsens, read at a glance rather than as a stat.
    float r = Utility::clamp(2.0f - healthPct * 2.0f, 0.0f, 1.0f);
    float g = Utility::clamp(healthPct * 2.0f, 0.0f, 1.0f);

    glPushMatrix();
    glTranslatef(x, y, 0.0f);

    glColor3f(0.12f, 0.12f, 0.12f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 14.0f);
    glVertex2f(-10.0f, 4.0f);
    glVertex2f(-10.0f, -10.0f);
    glVertex2f(10.0f, -10.0f);
    glVertex2f(10.0f, 4.0f);
    glEnd();

    glColor3f(r, g, 0.15f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 11.0f);
    glVertex2f(-7.5f, 3.0f);
    glVertex2f(-7.5f, -7.5f);
    glVertex2f(7.5f, -7.5f);
    glVertex2f(7.5f, 3.0f);
    glEnd();

    // Crack lines appear as condition worsens.
    if (healthPct < 0.66f)
    {
        glColor3f(0.05f, 0.05f, 0.05f);
        glLineWidth(1.5f);
        glBegin(GL_LINES);
        glVertex2f(-2.0f, 8.0f);
        glVertex2f(2.0f, -1.0f);
        glEnd();
    }
    if (healthPct < 0.33f)
    {
        glColor3f(0.05f, 0.05f, 0.05f);
        glBegin(GL_LINES);
        glVertex2f(3.0f, 4.0f);
        glVertex2f(-1.0f, -6.0f);
        glEnd();
    }

    glPopMatrix();

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(x + 20.0f, y - 5.0f, "HULL");
}

void HUD::draw(const Player& player, int level) const
{
    float healthPct = static_cast<float>(player.getHealth()) / player.getMaxHealth();
    drawStatusIcon(35.0f, 30.0f, healthPct);

    char buf[64];

    // Score
    std::snprintf(buf, sizeof(buf), "Score: %d", player.getScore());
    drawText(20.0f, 560.0f, buf);

    // Lives shown as small ship icons rather than a number-only readout.
    for (int i = 0; i < player.getLives(); ++i)
    {
        glPushMatrix();
        glTranslatef(20.0f + i * 18.0f, 535.0f, 0.0f);
        glColor3f(0.3f, 0.75f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(0.0f, 8.0f);
        glVertex2f(-6.0f, -5.0f);
        glVertex2f(6.0f, -5.0f);
        glEnd();
        glPopMatrix();
    }

    // Level
    std::snprintf(buf, sizeof(buf), "Level: %d", level);
    drawText(700.0f, 560.0f, buf);

    // Shield indicator
    if (player.isShieldActive())
        drawText(90.0f, 24.0f, "SHIELD ACTIVE");
}
