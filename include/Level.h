#pragma once
#include "Enemy.h"

// ---------------------------------------------------------------------------
// Level.h
// Defines the enemy/asteroid spawn schedule for one level, and reports when
// the level's content is exhausted so Game.cpp can trigger the boss fight
// and progression to the next level.
// ---------------------------------------------------------------------------

class Level
{
public:
    explicit Level(int levelNumber);

    // Advances the spawn timeline. Returns true if a new enemy should be
    // spawned this frame (caller then reads getNextEnemyType/Position).
    void update(float dt);

    bool hasEnemyToSpawn() const { return enemyReady; }
    EnemyType consumeEnemyType();
    Vec2 consumeEnemySpawnPosition();

    bool hasAsteroidToSpawn() const { return asteroidReady; }
    float consumeAsteroidSize();
    Vec2 consumeAsteroidSpawnPosition();

    // True once every scheduled enemy has spawned (asteroids are ambient
    // and don't block progression). Game.cpp waits for all enemies to also
    // be cleared before spawning the boss.
    bool isComplete() const { return enemiesSpawned >= totalEnemies; }

    int getLevelNumber() const { return levelNumber; }
    int getTotalEnemies() const { return totalEnemies; }

private:
    int levelNumber;
    int totalEnemies;
    int enemiesSpawned;

    float spawnTimer;
    float spawnInterval;

    float asteroidTimer;
    float asteroidInterval;

    bool enemyReady;
    EnemyType nextEnemyType;
    Vec2 nextEnemyPosition;

    bool asteroidReady;
    float nextAsteroidSize;
    Vec2 nextAsteroidPosition;
};
