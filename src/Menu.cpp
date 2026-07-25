#include "Menu.h"
#include <cstdio>
#include <cstring>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

static const float WORLD_WIDTH = 800.0f;

void Menu::drawCenteredText(float y, const char* text, void* font, float r, float g, float b) const
{
    int width = 0;
    for (const char* c = text; *c != '\0'; ++c)
        width += glutBitmapWidth(font, *c);

    float x = (WORLD_WIDTH - static_cast<float>(width)) * 0.5f;

    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; ++c)
        glutBitmapCharacter(font, *c);
}

void Menu::drawWrappedParagraph(float centerX, float topY, float lineHeight,
                                 const char* const* lines, int lineCount,
                                 void* font, float r, float g, float b) const
{
    glColor3f(r, g, b);
    for (int i = 0; i < lineCount; ++i)
    {
        int width = 0;
        for (const char* c = lines[i]; *c != '\0'; ++c)
            width += glutBitmapWidth(font, *c);

        float x = centerX - static_cast<float>(width) * 0.5f;
        float y = topY - static_cast<float>(i) * lineHeight;

        glRasterPos2f(x, y);
        for (const char* c = lines[i]; *c != '\0'; ++c)
            glutBitmapCharacter(font, *c);
    }
}

void Menu::drawStoryPage(int pageIndex, int totalPages) const
{
    // Dim background panel so the crawl text stays readable over the
    // starfield that keeps drifting behind it.
    glColor4f(0.0f, 0.0f, 0.0f, 0.45f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(WORLD_WIDTH, 0.0f);
    glVertex2f(WORLD_WIDTH, 600.0f);
    glVertex2f(0.0f, 600.0f);
    glEnd();

    static const char* page0[] = {
        "The year is 2547.",
        "",
        "The Kryll Dominion has burned through six systems",
        "in as many months, leaving nothing behind but ash",
        "and silence on every world they touch."
    };
    static const char* page1[] = {
        "Earth's Combined Fleet made its stand at the edge",
        "of the Sol system. It did not go well.",
        "",
        "Of three hundred ships, one remains."
    };
    static const char* page2[] = {
        "That ship is yours.",
        "",
        "A single fighter, patched together from salvage",
        "and stubbornness, standing between the Dominion",
        "and the last billion people who call Earth home."
    };
    static const char* page3[] = {
        "Command has one order left to give:",
        "",
        "Hold the line. However long it takes.",
        "Whatever it costs.",
        "",
        "You are the last hope."
    };

    struct Page { const char* const* lines; int count; };
    static const Page pages[] = {
        { page0, 5 }, { page1, 4 }, { page2, 5 }, { page3, 6 }
    };

    int idx = pageIndex;
    if (idx < 0) idx = 0;
    if (idx >= totalPages) idx = totalPages - 1;

    drawCenteredText(470.0f, "GALAXY DEFENDER: LAST HOPE",
                      GLUT_BITMAP_TIMES_ROMAN_24, 0.4f, 0.75f, 1.0f);

    drawWrappedParagraph(WORLD_WIDTH * 0.5f, 380.0f, 26.0f,
                          pages[idx].lines, pages[idx].count,
                          GLUT_BITMAP_HELVETICA_18, 0.92f, 0.92f, 0.95f);

    char footer[32];
    std::snprintf(footer, sizeof(footer), "%d / %d", idx + 1, totalPages);
    drawCenteredText(130.0f, footer, GLUT_BITMAP_HELVETICA_12, 0.6f, 0.6f, 0.65f);

    const char* prompt = (idx + 1 < totalPages)
        ? "Press ENTER to continue"
        : "Press ENTER to begin";
    drawCenteredText(95.0f, prompt, GLUT_BITMAP_HELVETICA_18, 0.85f, 0.85f, 0.9f);

    drawCenteredText(65.0f, "(ESC to skip)", GLUT_BITMAP_HELVETICA_12, 0.5f, 0.5f, 0.55f);
}

void Menu::drawMainMenu() const
{
    drawCenteredText(420.0f, "GALAXY DEFENDER: LAST HOPE",
                      GLUT_BITMAP_TIMES_ROMAN_24, 0.3f, 0.8f, 1.0f);

    drawCenteredText(340.0f, "Press ENTER to Start",
                      GLUT_BITMAP_HELVETICA_18, 1.0f, 1.0f, 1.0f);

    drawCenteredText(280.0f, "Move: WASD / Arrow Keys    Shoot: SPACE",
                      GLUT_BITMAP_HELVETICA_12, 0.7f, 0.7f, 0.7f);

    drawCenteredText(255.0f, "Shield: E    Pause: P    Quit: ESC",
                      GLUT_BITMAP_HELVETICA_12, 0.7f, 0.7f, 0.7f);
}

void Menu::drawPauseOverlay() const
{
    glColor4f(0.0f, 0.0f, 0.0f, 0.55f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(WORLD_WIDTH, 0.0f);
    glVertex2f(WORLD_WIDTH, 600.0f);
    glVertex2f(0.0f, 600.0f);
    glEnd();

    drawCenteredText(320.0f, "PAUSED", GLUT_BITMAP_TIMES_ROMAN_24, 1.0f, 1.0f, 1.0f);
    drawCenteredText(280.0f, "Press P to Resume", GLUT_BITMAP_HELVETICA_18, 0.8f, 0.8f, 0.8f);
}

void Menu::drawGameOver(int finalScore) const
{
    drawCenteredText(360.0f, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24, 1.0f, 0.2f, 0.2f);

    char buf[64];
    std::snprintf(buf, sizeof(buf), "Final Score: %d", finalScore);
    drawCenteredText(310.0f, buf, GLUT_BITMAP_HELVETICA_18, 1.0f, 1.0f, 1.0f);

    drawCenteredText(260.0f, "Press ENTER to Restart", GLUT_BITMAP_HELVETICA_18, 0.8f, 0.8f, 0.8f);
}

void Menu::drawVictory(int finalScore) const
{
    drawCenteredText(360.0f, "VICTORY!", GLUT_BITMAP_TIMES_ROMAN_24, 0.3f, 1.0f, 0.4f);

    char buf[64];
    std::snprintf(buf, sizeof(buf), "Final Score: %d", finalScore);
    drawCenteredText(310.0f, buf, GLUT_BITMAP_HELVETICA_18, 1.0f, 1.0f, 1.0f);

    drawCenteredText(260.0f, "Press ENTER to Play Again", GLUT_BITMAP_HELVETICA_18, 0.8f, 0.8f, 0.8f);
}
