#pragma once
#include <vector>

// ---------------------------------------------------------------------------
// Animation.h
// STUB: frame-based sprite animation helper. Not used by the primitive
// renderer yet, but ready for when Texture.h is filled in with real sprite
// sheets — each Animation would hold a list of texture-atlas frame indices
// and a per-frame duration, advanced in update() and queried by draw code
// via getCurrentFrame().
// ---------------------------------------------------------------------------

class Animation
{
public:
    Animation();

    void addFrame(int frameIndex, float duration);
    void update(float dt);
    void reset();

    int getCurrentFrame() const;
    bool isFinished() const { return finished; }
    void setLooping(bool loop) { looping = loop; }

private:
    struct Frame
    {
        int index;
        float duration;
    };

    std::vector<Frame> frames;
    int currentFrameIndex;
    float frameTimer;
    bool looping;
    bool finished;
};
