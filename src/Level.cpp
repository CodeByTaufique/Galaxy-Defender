#include "Level.h"
#include <algorithm>

static const float WORLD_WIDTH = 800.0f;
static const float WORLD_HEIGHT = 600.0f;

Level::Level(int levelNum)
    : levelNumber(levelNum), enemiesSpawned(0), spawnTimer(0.0f),
      asteroidTimer(0.0f), enemyReady(false), nextEnemyType(EnemyType::DRONE),
      asteroidReady(false), nextAsteroidSize(30.0f)
{
    // Each level gets progressively more enemies and a faster spawn rate.
    totalEnemies = 8 + levelNumber * 4;
    spawnInterval = std::max(0.5f, 1.4f - levelNumber * 0.15f);
    asteroidInterval = 2.2f;
}

void Level::update(float dt)
{
    enemyReady = false;
    asteroidReady = false;

    if (enemiesSpawned < totalEnemies)
    {
        spawnTimer += dt;
        if (spawnTimer >= spawnInterval)
        {
            spawnTimer = 0.0f;
            enemyReady = true;
            enemiesSpawned++;

            nextEnemyPosition = Vec2(Utility::randomFloat(40.0f, WORLD_WIDTH - 40.0f),
                                      WORLD_HEIGHT + 30.0f);

            // Mix of enemy types, with tougher types appearing more as
            // the level number increases.
            int roll = Utility::randomInt(0, 100);
            if (levelNumber >= 3 && roll < 20)
                nextEnemyType = EnemyType::GUNSHIP;
            else if (levelNumber >= 2 && roll < 50)
                nextEnemyType = EnemyType::FIGHTER;
            else
                nextEnemyType = EnemyType::DRONE;
        }
    }

    asteroidTimer += dt;
    if (asteroidTimer >= asteroidInterval)
    {
        asteroidTimer = 0.0f;
        asteroidReady = true;
        nextAsteroidPosition = Vec2(Utility::randomFloat(30.0f, WORLD_WIDTH - 30.0f),
                                     WORLD_HEIGHT + 40.0f);
        nextAsteroidSize = Utility::randomFloat(18.0f, 38.0f);
    }
}

EnemyType Level::consumeEnemyType()
{
    return nextEnemyType;
}

Vec2 Level::consumeEnemySpawnPosition()
{
    return nextEnemyPosition;
}

float Level::consumeAsteroidSize()
{
    return nextAsteroidSize;
}

Vec2 Level::consumeAsteroidSpawnPosition()
{
    return nextAsteroidPosition;
}
