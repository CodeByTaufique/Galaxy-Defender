#pragma once

// ---------------------------------------------------------------------------
// Timer.h
// Two small helpers:
//   - Timer:      tracks elapsed wall-clock time and computes per-frame delta.
//   - Cooldown:   a simple countdown used for fire rate, invulnerability, etc.
// ---------------------------------------------------------------------------

class Timer
{
public:
    Timer();

    // Call once per frame. Returns delta time in seconds since the last call.
    float tick();

    float getElapsed() const { return elapsedTotal; }

private:
    int lastMillis;
    float elapsedTotal;
};

class Cooldown
{
public:
    explicit Cooldown(float durationSeconds = 0.0f);

    void start(float durationSeconds);
    void update(float dt);

    bool isReady() const { return remaining <= 0.0f; }
    float getRemaining() const { return remaining; }

private:
    float remaining;
};
