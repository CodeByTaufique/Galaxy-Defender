#include "Animation.h"

Animation::Animation()
    : currentFrameIndex(0), frameTimer(0.0f), looping(true), finished(false)
{
}

void Animation::addFrame(int frameIndex, float duration)
{
    frames.push_back({frameIndex, duration});
}

void Animation::reset()
{
    currentFrameIndex = 0;
    frameTimer = 0.0f;
    finished = false;
}

void Animation::update(float dt)
{
    if (frames.empty() || finished) return;

    frameTimer += dt;
    while (frameTimer >= frames[currentFrameIndex].duration)
    {
        frameTimer -= frames[currentFrameIndex].duration;
        currentFrameIndex++;

        if (currentFrameIndex >= static_cast<int>(frames.size()))
        {
            if (looping)
            {
                currentFrameIndex = 0;
            }
            else
            {
                currentFrameIndex = static_cast<int>(frames.size()) - 1;
                finished = true;
                break;
            }
        }
    }
}

int Animation::getCurrentFrame() const
{
    if (frames.empty()) return -1;
    return frames[currentFrameIndex].index;
}
