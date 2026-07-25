#pragma once
#include <string>

// ---------------------------------------------------------------------------
// Texture.h
// STUB: not used by the current primitive-shape renderer.
//
// This is the hook for swapping colored GL primitives for real sprites
// later. Intended usage once implemented (e.g. with stb_image):
//
//   Texture shipTex;
//   shipTex.loadFromFile("assets/textures/player_ship.png");
//   shipTex.bind();
//   // draw a textured quad with glTexCoord2f / glVertex2f ...
//
// GLEW is already initialized in main.cpp, so GL_TEXTURE_2D and friends are
// available as soon as this class is filled in.
// ---------------------------------------------------------------------------

class Texture
{
public:
    Texture();
    ~Texture();

    // Loads an image file from disk and uploads it to the GPU.
    // Returns true on success. NOT YET IMPLEMENTED.
    bool loadFromFile(const std::string& path);

    void bind() const;
    void unbind() const;

    unsigned int getId() const { return textureId; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

private:
    unsigned int textureId;
    int width;
    int height;
};
