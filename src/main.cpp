// ---------------------------------------------------------------------------
// main.cpp
// Entry point. Sets up the FreeGLUT window and OpenGL context, initializes
// GLEW, creates the single Game instance, and wires GLUT's C-style callback
// API to it via thin free-function wrappers (GLUT cannot call member
// functions directly).
// ---------------------------------------------------------------------------

#include "Game.h"

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glew.h>
#include <GL/freeglut.h>
#endif

#include <cstdio>

static Game game;
static Timer frameTimer;

static const int WINDOW_WIDTH = 800;
static const int WINDOW_HEIGHT = 600;

// --- GLUT callback wrappers -------------------------------------------------

void displayCallback()
{
    game.render();
}

void idleCallback()
{
    float dt = frameTimer.tick();
    game.update(dt);
    glutPostRedisplay();
}

void reshapeCallback(int width, int height)
{
    game.onReshape(width, height);
}

void keyboardDownCallback(unsigned char key, int x, int y)
{
    game.onKeyDown(key, x, y);
}

void keyboardUpCallback(unsigned char key, int x, int y)
{
    game.onKeyUp(key, x, y);
}

void specialDownCallback(int key, int x, int y)
{
    game.onSpecialKeyDown(key, x, y);
}

void specialUpCallback(int key, int x, int y)
{
    game.onSpecialKeyUp(key, x, y);
}

// --- OpenGL / GL state setup -------------------------------------------------

static void initGL()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST); // this is a fully 2D game
    glClearColor(0.02f, 0.02f, 0.08f, 1.0f);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Galaxy Defender: Last Hope");

#ifndef __APPLE__
    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK)
    {
        std::fprintf(stderr, "GLEW init failed: %s\n", glewGetErrorString(glewStatus));
        return 1;
    }
#endif

    initGL();

    glutDisplayFunc(displayCallback);
    glutIdleFunc(idleCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardDownCallback);
    glutKeyboardUpFunc(keyboardUpCallback);
    glutSpecialFunc(specialDownCallback);
    glutSpecialUpFunc(specialUpCallback);

    // Initial projection matrix (also set on reshape).
    game.onReshape(WINDOW_WIDTH, WINDOW_HEIGHT);
    game.init();

    glutMainLoop();
    return 0;
}
