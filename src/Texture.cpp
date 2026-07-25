#include "Texture.h"
#include <cstdio>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#else
#include <GL/glew.h>
#include <GL/freeglut.h>
#endif

Texture::Texture() : textureId(0), width(0), height(0)
{
}

Texture::~Texture()
{
    if (textureId != 0)
        glDeleteTextures(1, &textureId);
}

bool Texture::loadFromFile(const std::string& path)
{
    // STUB: Wire this up to stb_image (or SOIL2) when the project moves
    // from primitive-shape rendering to real sprite art. Example plan:
    //
    //   int channels;
    //   unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
    //   if (!data) return false;
    //   glGenTextures(1, &textureId);
    //   glBindTexture(GL_TEXTURE_2D, textureId);
    //   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
    //                GL_UNSIGNED_BYTE, data);
    //   glGenerateMipmap(GL_TEXTURE_2D);
    //   stbi_image_free(data);
    //   return true;

    std::fprintf(stderr, "Texture::loadFromFile not implemented yet (%s)\n", path.c_str());
    return false;
}

void Texture::bind() const
{
    if (textureId != 0)
        glBindTexture(GL_TEXTURE_2D, textureId);
}

void Texture::unbind() const
{
    glBindTexture(GL_TEXTURE_2D, 0);
}
