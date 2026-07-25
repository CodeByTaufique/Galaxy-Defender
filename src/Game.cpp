#include "Game.h"
#include "Collision.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

static const int TOTAL_STORY_PAGES = 4;

Game::Game()
    : state(GameState::STORY), score(0), level(1), bossActive(false),
      bossDefeatedThisLevel(false), storyPage(0), moveUp(false), moveDown(false),
      moveLeft(false), moveRight(false), firing(false)
{
}

void Game::init()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    audio.init();
    particles.spawnStarField(120, WORLD_WIDTH, WORLD_HEIGHT);
    resetGame();
}

void Game::resetGame()
{
    player.reset();
    enemies.clear();
    boss.reset();
    asteroids.clear();
    powerUps.clear();
    explosions.clear();
    score = 0;
    level = 1;
    bossActive = false;
    bossDefeatedThisLevel = false;
    startLevel(level);
}

void Game::startLevel(int levelNum)
{
    currentLevel = std::make_unique<Level>(levelNum);
    bossActive = false;
    bossDefeatedThisLevel = false;
    boss.reset();
}

// ---------------------------------------------------------------------------
// Update
// ---------------------------------------------------------------------------

void Game::update(float dt)
{
    particles.update(dt);
    camera.update(dt);

    switch (state)
    {
        case GameState::PLAYING:
            updatePlaying(dt);
            break;
        default:
            break; // Menu/paused/gameover/win screens are static.
    }
}

void Game::updatePlaying(float dt)
{
    // --- Player input -> movement ---
    float dx = 0.0f, dy = 0.0f;
    if (moveLeft) dx -= 1.0f;
    if (moveRight) dx += 1.0f;
    if (moveUp) dy += 1.0f;
    if (moveDown) dy -= 1.0f;
    player.setMoveDirection(dx, dy);
    if (firing) player.requestShoot();

    player.update(dt);

    if (!player.isAlive())
    {
        state = GameState::GAMEOVER;
        return;
    }

    // --- Level spawning (only while boss isn't active) ---
    if (!bossActive)
    {
        currentLevel->update(dt);

        if (currentLevel->hasEnemyToSpawn())
        {
            enemies.emplace_back(currentLevel->consumeEnemySpawnPosition(),
                                  currentLevel->consumeEnemyType());
        }
        if (currentLevel->hasAsteroidToSpawn())
        {
            asteroids.emplace_back(currentLevel->consumeAsteroidSpawnPosition(),
                                    currentLevel->consumeAsteroidSize());
        }
    }

    // --- Update entities ---
    for (auto& e : enemies) e.update(dt, player.getPosition());
    for (auto& a : asteroids) a.update(dt);
    for (auto& p : powerUps) p.update(dt);
    for (auto& ex : explosions) ex.update(dt);
    if (boss) boss->update(dt, player.getPosition());

    handleCollisions();

    // --- Cull dead entities ---
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                  [](const Enemy& e) { return !e.isAlive(); }),
                  enemies.end());
    asteroids.erase(std::remove_if(asteroids.begin(), asteroids.end(),
                                    [](const Asteroid& a) { return !a.isAlive(); }),
                     asteroids.end());
    powerUps.erase(std::remove_if(powerUps.begin(), powerUps.end(),
                                   [](const PowerUp& p) { return !p.isAlive(); }),
                    powerUps.end());
    explosions.erase(std::remove_if(explosions.begin(), explosions.end(),
                                     [](const Explosion& e) { return e.isFinished(); }),
                      explosions.end());

    if (boss && !boss->isAlive())
    {
        spawnExplosionAt(boss->getPosition(), 90.0f);
        particles.spawnBurst(boss->getPosition(), 60, 80.0f, 260.0f, 1.0f, 0.5f, 0.1f, 1.2f);
        player.addScore(2000);
        boss.reset();
        bossActive = false;
        bossDefeatedThisLevel = true;
    }

    checkLevelProgress();
}

void Game::checkLevelProgress()
{
    if (bossDefeatedThisLevel)
    {
        if (level >= 3)
        {
            state = GameState::WIN;
        }
        else
        {
            level++;
            startLevel(level);
        }
        return;
    }

    // Once the level's enemy schedule is exhausted and the field is clear,
    // spawn the boss for this level.
    if (!bossActive && currentLevel->isComplete() && enemies.empty())
    {
        bossActive = true;
        boss = std::make_unique<Boss>(Vec2(WORLD_WIDTH * 0.5f, WORLD_HEIGHT - 90.0f));
    }
}

void Game::spawnExplosionAt(Vec2 position, float size)
{
    explosions.emplace_back(position, size);
    particles.spawnBurst(position, 18, 40.0f, 140.0f, 1.0f, 0.6f, 0.2f, 0.5f);
}

void Game::spawnPowerUpAt(Vec2 position)
{
    // Not every death drops a power-up.
    if (Utility::randomInt(0, 100) > 25) return;

    int roll = Utility::randomInt(0, 6);
    PowerUpType type = static_cast<PowerUpType>(roll);
    powerUps.emplace_back(position, type);
}

void Game::handleCollisions()
{
    // Player bullets vs enemies
    for (auto& bullet : player.getBullets())
    {
        if (!bullet.isAlive()) continue;

        for (auto& enemy : enemies)
        {
            if (!enemy.isAlive()) continue;
            if (Collision::circleCircle(bullet.getPosition(), bullet.getRadius(),
                                         enemy.getPosition(), enemy.getRadius()))
            {
                enemy.takeDamage(bullet.getDamage());
                bullet.kill();
                if (!enemy.isAlive())
                {
                    spawnExplosionAt(enemy.getPosition(), enemy.getRadius() * 1.8f);
                    spawnPowerUpAt(enemy.getPosition());
                    player.addScore(enemy.getScoreValue());
                }
                break;
            }
        }

        if (!bullet.isAlive()) continue;

        for (auto& asteroid : asteroids)
        {
            if (!asteroid.isAlive()) continue;
            if (Collision::circleCircle(bullet.getPosition(), bullet.getRadius(),
                                         asteroid.getPosition(), asteroid.getRadius()))
            {
                asteroid.takeDamage(bullet.getDamage());
                bullet.kill();
                if (!asteroid.isAlive())
                {
                    spawnExplosionAt(asteroid.getPosition(), asteroid.getRadius() * 1.5f);
                    player.addScore(asteroid.getScoreValue());
                }
                break;
            }
        }

        if (!bullet.isAlive()) continue;

        if (boss && boss->isAlive() &&
            Collision::circleCircle(bullet.getPosition(), bullet.getRadius(),
                                     boss->getPosition(), boss->getRadius()))
        {
            boss->takeDamage(bullet.getDamage());
            bullet.kill();
        }
    }

    // Enemy bullets vs player
    for (auto& enemy : enemies)
    {
        for (auto& bullet : enemy.getBullets())
        {
            if (!bullet.isAlive()) continue;
            if (Collision::circleCircle(bullet.getPosition(), bullet.getRadius(),
                                         player.getPosition(), player.getRadius()))
            {
                player.takeDamage(bullet.getDamage());
                bullet.kill();
            }
        }
    }

    // Boss bullets vs player, and boss laser vs player
    if (boss)
    {
        for (auto& bullet : boss->getBullets())
        {
            if (!bullet.isAlive()) continue;
            if (Collision::circleCircle(bullet.getPosition(), bullet.getRadius(),
                                         player.getPosition(), player.getRadius()))
            {
                player.takeDamage(bullet.getDamage());
                bullet.kill();
            }
        }

        if (!boss->isEntering() && boss->isLaserActive() &&
            Collision::circleVerticalBeam(player.getPosition(), player.getRadius(),
                                           boss->getLaserX(), 6.0f))
        {
            player.takeDamage(1); // per-frame tick damage while standing in the beam
        }
    }

    // Enemies/asteroids vs player (contact damage)
    for (auto& enemy : enemies)
    {
        if (!enemy.isAlive()) continue;
        if (Collision::circleCircle(enemy.getPosition(), enemy.getRadius(),
                                     player.getPosition(), player.getRadius()))
        {
            player.takeDamage(enemy.getDamage());
            enemy.die();
            spawnExplosionAt(enemy.getPosition(), enemy.getRadius() * 1.8f);
        }
    }

    for (auto& asteroid : asteroids)
    {
        if (!asteroid.isAlive()) continue;
        if (Collision::circleCircle(asteroid.getPosition(), asteroid.getRadius(),
                                     player.getPosition(), player.getRadius()))
        {
            player.takeDamage(asteroid.getContactDamage());
            asteroid.takeDamage(9999);
            spawnExplosionAt(asteroid.getPosition(), asteroid.getRadius() * 1.5f);
        }
    }

    if (boss && boss->isAlive() && !boss->isEntering() &&
        Collision::circleCircle(boss->getPosition(), boss->getRadius(),
                                 player.getPosition(), player.getRadius()))
    {
        player.takeDamage(boss->getContactDamage());
    }

    // Power-ups vs player
    for (auto& pu : powerUps)
    {
        if (!pu.isAlive()) continue;
        if (Collision::circleCircle(pu.getPosition(), pu.getRadius(),
                                     player.getPosition(), player.getRadius()))
        {
            switch (pu.getType())
            {
                case PowerUpType::HEALTH:        player.heal(30); break;
                case PowerUpType::SHIELD:        player.grantShield(6.0f); break;
                case PowerUpType::DOUBLE_DAMAGE: player.grantDoubleDamage(8.0f); break;
                case PowerUpType::RAPID_FIRE:    player.grantRapidFire(8.0f); break;
                case PowerUpType::BOMB:
                {
                    // Clears the screen of regular enemies and asteroids.
                    for (auto& e : enemies)
                    {
                        if (e.isAlive())
                        {
                            spawnExplosionAt(e.getPosition(), e.getRadius() * 1.8f);
                            player.addScore(e.getScoreValue());
                        }
                        e.die();
                    }
                    for (auto& a : asteroids)
                    {
                        if (a.isAlive())
                            spawnExplosionAt(a.getPosition(), a.getRadius() * 1.5f);
                        a.takeDamage(9999);
                    }
                    break;
                }
                case PowerUpType::ENERGY:     player.addScore(50); break;
                case PowerUpType::EXTRA_LIFE: player.grantExtraLife(); break;
            }
            pu.collect();
        }
    }
}

// ---------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------

void Game::onKeyDown(unsigned char key, int, int)
{
    switch (key)
    {
        case 'w': case 'W': moveUp = true; break;
        case 's': case 'S': moveDown = true; break;
        case 'a': case 'A': moveLeft = true; break;
        case 'd': case 'D': moveRight = true; break;
        case ' ': firing = true; break;
        case 'e': case 'E':
            if (state == GameState::PLAYING) player.activateShield();
            break;
        case 'p': case 'P':
            if (state == GameState::PLAYING) state = GameState::PAUSED;
            else if (state == GameState::PAUSED) state = GameState::PLAYING;
            break;
        case 13: // Enter
            if (state == GameState::STORY)
            {
                storyPage++;
                if (storyPage >= TOTAL_STORY_PAGES) state = GameState::MENU;
            }
            else if (state == GameState::MENU) { resetGame(); state = GameState::PLAYING; }
            else if (state == GameState::GAMEOVER) { resetGame(); state = GameState::PLAYING; }
            else if (state == GameState::WIN) { resetGame(); state = GameState::PLAYING; }
            break;
        case 27: // ESC
            if (state == GameState::STORY) { state = GameState::MENU; break; }
            std::exit(0);
        default:
            break;
    }
}

void Game::onKeyUp(unsigned char key, int, int)
{
    switch (key)
    {
        case 'w': case 'W': moveUp = false; break;
        case 's': case 'S': moveDown = false; break;
        case 'a': case 'A': moveLeft = false; break;
        case 'd': case 'D': moveRight = false; break;
        case ' ': firing = false; break;
        default: break;
    }
}

void Game::onSpecialKeyDown(int key, int, int)
{
    switch (key)
    {
        case GLUT_KEY_UP:    moveUp = true; break;
        case GLUT_KEY_DOWN:  moveDown = true; break;
        case GLUT_KEY_LEFT:  moveLeft = true; break;
        case GLUT_KEY_RIGHT: moveRight = true; break;
        default: break;
    }
}

void Game::onSpecialKeyUp(int key, int, int)
{
    switch (key)
    {
        case GLUT_KEY_UP:    moveUp = false; break;
        case GLUT_KEY_DOWN:  moveDown = false; break;
        case GLUT_KEY_LEFT:  moveLeft = false; break;
        case GLUT_KEY_RIGHT: moveRight = false; break;
        default: break;
    }
}

void Game::onReshape(int width, int height)
{
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WORLD_WIDTH, 0, WORLD_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
}

// ---------------------------------------------------------------------------
// Render
// ---------------------------------------------------------------------------

void Game::renderBackground() const
{
    // Deep space gradient backdrop.
    glBegin(GL_QUADS);
    glColor3f(0.02f, 0.02f, 0.08f);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(WORLD_WIDTH, 0.0f);
    glColor3f(0.05f, 0.03f, 0.15f);
    glVertex2f(WORLD_WIDTH, WORLD_HEIGHT);
    glVertex2f(0.0f, WORLD_HEIGHT);
    glEnd();

    particles.draw();
}

void Game::renderPlaying() const
{
    for (const auto& a : asteroids) a.draw();
    for (const auto& e : enemies) e.draw();
    if (boss) boss->draw();
    player.draw();
    for (const auto& pu : powerUps) pu.draw();
    for (const auto& ex : explosions) ex.draw();

    hud.draw(player, level);
}

void Game::render() const
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    renderBackground();

    switch (state)
    {
        case GameState::STORY:
            menu.drawStoryPage(storyPage, TOTAL_STORY_PAGES);
            break;

        case GameState::MENU:
            menu.drawMainMenu();
            break;

        case GameState::PLAYING:
            renderPlaying();
            break;

        case GameState::PAUSED:
            renderPlaying();
            menu.drawPauseOverlay();
            break;

        case GameState::GAMEOVER:
            renderPlaying();
            menu.drawGameOver(player.getScore());
            break;

        case GameState::WIN:
            renderPlaying();
            menu.drawVictory(player.getScore());
            break;

        default:
            break;
    }

    glutSwapBuffers();
}
