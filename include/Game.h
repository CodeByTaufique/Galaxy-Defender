#pragma once
#include <vector>
#include <memory>

#include "Player.h"
#include "Enemy.h"
#include "Boss.h"
#include "Asteroid.h"
#include "PowerUp.h"
#include "Explosion.h"
#include "Particle.h"
#include "HUD.h"
#include "Menu.h"
#include "Level.h"
#include "Timer.h"
#include "Camera.h"
#include "Audio.h"

// ---------------------------------------------------------------------------
// Game.h
// The top-level game object. Owns every entity collection, drives the
// update/render loop, handles input, and manages state transitions between
// menu, gameplay, pause, game-over, and victory.
//
// main.cpp creates a single Game instance and forwards all GLUT callbacks
// into it (see main.cpp for the thin free-function wrappers GLUT requires).
// ---------------------------------------------------------------------------

enum class GameState
{
    STORY,
    MENU,
    PLAYING,
    PAUSED,
    SETTINGS,
    SHOP,
    GAMEOVER,
    WIN
};

class Game
{
public:
    Game();

    void init();
    void update(float dt);
    void render() const;

    // Input handlers, called from main.cpp's GLUT callback wrappers.
    void onKeyDown(unsigned char key, int x, int y);
    void onKeyUp(unsigned char key, int x, int y);
    void onSpecialKeyDown(int key, int x, int y);
    void onSpecialKeyUp(int key, int x, int y);
    void onReshape(int width, int height);

    static const int WORLD_WIDTH = 800;
    static const int WORLD_HEIGHT = 600;

private:
    GameState state;
    int score;
    int level;

    Player player;
    std::vector<Enemy> enemies;
    std::unique_ptr<Boss> boss;
    std::vector<Asteroid> asteroids;
    std::vector<PowerUp> powerUps;
    std::vector<Explosion> explosions;
    ParticleSystem particles;

    std::unique_ptr<Level> currentLevel;
    bool bossActive;
    bool bossDefeatedThisLevel;

    int storyPage;

    HUD hud;
    Menu menu;
    Camera camera;
    AudioManager audio;
    Timer timer;

    // Input state
    bool moveUp, moveDown, moveLeft, moveRight;
    bool firing;

    void resetGame();
    void startLevel(int levelNum);
    void spawnPowerUpAt(Vec2 position);
    void spawnExplosionAt(Vec2 position, float size);

    void updatePlaying(float dt);
    void handleCollisions();
    void checkLevelProgress();

    void renderBackground() const;
    void renderPlaying() const;
};
