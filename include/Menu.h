#pragma once

// ---------------------------------------------------------------------------
// Menu.h
// Draws the main menu, pause overlay, game-over, and victory screens.
// Purely presentational — Game.cpp owns the GameState and decides which
// screen to render.
// ---------------------------------------------------------------------------

class Menu
{
public:
    void drawMainMenu() const;
    void drawPauseOverlay() const;
    void drawGameOver(int finalScore) const;
    void drawVictory(int finalScore) const;

    // Draws one page of the pre-game story crawl. pageIndex selects which
    // page's text to show; totalPages is used for the "page x/y" footer.
    void drawStoryPage(int pageIndex, int totalPages) const;

private:
    void drawCenteredText(float y, const char* text, void* font, float r, float g, float b) const;
    void drawWrappedParagraph(float centerX, float topY, float lineHeight,
                               const char* const* lines, int lineCount,
                               void* font, float r, float g, float b) const;
};
