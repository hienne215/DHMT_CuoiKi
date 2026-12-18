#include <GL/freeglut.h>
#include "game/BasicGame.h"
#include <chrono>
#include <string>

Game game;
FrameBuffer image(800, 450);
int windowWidth = 1120, windowHeight = 630;
bool smokeTest = false;
int frames = 0;
double measuredFps = 0;
double fpsSeconds = 0;
int fpsFrames = 0;
auto lastDisplay = std::chrono::steady_clock::now();
auto previousTime = std::chrono::steady_clock::now();

// Chương 2–3: chữ bitmap do GLUT hỗ trợ, không phải thuật toán tự cài.
void text(int x, int y, const std::string &message)
{
    glRasterPos2f(2.0f * x / windowWidth - 1, 1 - 2.0f * y / windowHeight);
    for (unsigned char character : message)
    {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, character);
    }
}
void display()
{
    auto now = std::chrono::steady_clock::now();
    fpsSeconds += std::chrono::duration<double>(now - lastDisplay).count();
    lastDisplay = now;
    fpsFrames++;
    if (fpsSeconds >= 0.5)
    {
        measuredFps = fpsFrames / fpsSeconds;
        fpsSeconds = 0;
        fpsFrames = 0;
    }
    drawGame(image, game);
    glClear(GL_COLOR_BUFFER_BIT);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glRasterPos2f(-1, 1);
    glPixelZoom(float(windowWidth) / image.width, -float(windowHeight) / image.height);
    glDrawPixels(image.width, image.height, GL_RGB, GL_UNSIGNED_BYTE, image.pixels.data());
    glColor3f(0.7f, 0.9f, 1);
    text(28, 30, "HULL INTEGRITY");
    text(windowWidth / 2 - 80, 28, "SPACE ODYSSEY");
    text(windowWidth - 125, 50, "FPS " + std::to_string(int(measuredFps)));
    text(25, windowHeight - 24, "WASD: MOVE   SPACE: FIRE   P: PAUSE   O: PROJECTION   ESC: MENU");
    text(windowWidth - 310, 28,
         "SCORE " + std::to_string(game.score) + "   TIME " + std::to_string(int(game.elapsed)) +
             "/60");
    if (game.state == State::Menu)
    {
        text(windowWidth / 2 - 150, windowHeight / 2 - 40, "ENTER: START / SURVIVE 60 SECONDS");
    }
    if (game.state == State::Pause)
    {
        text(windowWidth / 2 - 90, windowHeight / 2 - 40, "PAUSED - P: RESUME");
    }
    if (game.state == State::GameOver)
    {
        text(windowWidth / 2 - 130, windowHeight / 2 - 40, "GAME OVER - ENTER: RESTART");
    }
    if (game.state == State::Victory)
    {
        text(windowWidth / 2 - 130, windowHeight / 2 - 40, "VICTORY - ENTER: RESTART");
    }
    glutSwapBuffers();
    if (smokeTest && ++frames >= 8)
    {
        image.savePPM("basic-smoke.ppm");
        glutLeaveMainLoop();
    }
}
void keyboard(unsigned char key, int, int)
{
    if (key >= 'A' && key <= 'Z')
    {
        key = key - 'A' + 'a';
    }
    game.keys[key] = true;
    if (key == 13)
    {
        game.start();
    }
    if (key == 27)
    {
        game.state = State::Menu;
        std::fill(game.keys, game.keys + 256, false);
    }
    if (key == 'p')
    {
        if (game.state == State::Playing)
        {
            game.state = State::Pause;
        }
        else if (game.state == State::Pause)
        {
            game.state = State::Playing;
        }
    }
    if (key == 'o')
    {
        game.perspective = !game.perspective;
    }
}
void keyboardUp(unsigned char key, int, int)
{
    if (key >= 'A' && key <= 'Z')
    {
        key = key - 'A' + 'a';
    }
    game.keys[key] = false;
}
void reshape(int width, int height)
{
    windowWidth = std::max(1, width);
    windowHeight = std::max(1, height);
    glViewport(0, 0, windowWidth, windowHeight);
}
void timer(int)
{
    auto now = std::chrono::steady_clock::now();
    double dt = std::chrono::duration<double>(now - previousTime).count();
    previousTime = now;
    game.update(dt);
    glutPostRedisplay();
    glutTimerFunc(8, timer, 0);
}
int main(int argc, char **argv)
{
    for (int index = 1; index < argc; index++)
    {
        if (std::string(argv[index]) == "--smoke")
        {
            smokeTest = true;
        }
    }
    if (smokeTest)
    {
        game.start();
        game.asteroids.push_back({{-2, 8, 1}});
        game.asteroids.push_back({{2, 12, -1}});
    }
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("SPACE ODYSSEY - BASIC");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    previousTime = std::chrono::steady_clock::now();
    glutTimerFunc(8, timer, 0);
    glutMainLoop();
}
