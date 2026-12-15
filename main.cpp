#include <GL/freeglut.h>
#include "game/AlgorithmLab.h"
#include <chrono>
#include <cstdlib>
#include <fstream>

Game game;
Models models;
Renderer renderer;
AlgorithmLab lab;
int windowWidth = 1120, windowHeight = 630, smokeFrames = 0;
bool smoke = false;
double animationTime = 0, fps = 0, fpsElapsed = 0;
int fpsFrames = 0;
std::chrono::steady_clock::time_point previousTime;
void keyboard(unsigned char key, int x, int y);

void drawFrame()
{
    if (game.state == State::Lab)
    {
        lab.draw(renderer, models, animationTime);
    }
    else
    {
        renderer.view = cameraMatrix(-PI / 2, 0.12, 9);
        renderer.begin();
        drawStars(renderer.image, animationTime);
        if (game.state == State::Menu || game.state == State::Controls ||
            game.state == State::HighScore)
        {
            renderer.view = cameraMatrix(-PI / 2, 0.22, 8);
            Matrix4 model = combine3D(scale3D(1.7, 1.7, 1.7), rotateZ(animationTime * 0.3));
            renderer.submit(models.ship, combine3D(model, translate3D(2.5, 0, 0)), {55, 221, 255});
            renderer.flush();
            drawMenu(renderer, game);
        }
        else
        {
            drawWorld(renderer, game, models);
            renderer.flush();
            drawWorldEffects(renderer, game);
            drawHUD(renderer, game, fps);
        }
    }
}
void display()
{
    drawFrame();
    glClear(GL_COLOR_BUFFER_BIT);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glRasterPos2f(-1, 1);
    glPixelZoom(float(windowWidth) / renderer.image.width,
                -float(windowHeight) / renderer.image.height);
    glDrawPixels(renderer.image.width, renderer.image.height, GL_RGB, GL_UNSIGNED_BYTE,
                 renderer.image.pixels.data());
    glutSwapBuffers();
    if (smoke)
    {
        smokeFrames++;
        if (smokeFrames == 1)
        {
            keyboard(13, 0, 0);
        }
        if (smokeFrames == 2)
        {
            keyboard('d', 0, 0);
            keyboard(' ', 0, 0);
            game.update(0.05);
            keyboard('p', 0, 0);
        }
        if (smokeFrames == 3)
        {
            keyboard('p', 0, 0);
        }
        if (smokeFrames == 4)
        {
            keyboard(27, 0, 0);
            keyboard('s', 0, 0);
            keyboard(13, 0, 0);
        }
        if (smokeFrames == 5)
        {
            keyboard('4', 0, 0);
            keyboard('h', 0, 0);
            keyboard('v', 0, 0);
        }
        if (smokeFrames >= 8)
        {
            renderer.image.savePPM("smoke.ppm");
            std::ofstream report("smoke-result.txt");
            bool passed = game.state == State::Lab && lab.group == 4 &&
                          renderer.shading == Shading::Lambert &&
                          renderer.visibility == Visibility::Wireframe && game.player.x > 0;
            report << (passed ? "PASS" : "FAIL")
                   << ": GLUT display/timer/double buffer, synthetic "
                      "menu/start/move/fire/pause/resume/Lab/mode callbacks: "
                   << smokeFrames << " frames\n";
            glutLeaveMainLoop();
        }
    }
}
void reshape(int width, int height)
{
    windowWidth = std::max(1, width);
    windowHeight = std::max(1, height);
    glViewport(0, 0, windowWidth, windowHeight);
}
void keyboard(unsigned char key, int, int)
{
    if (key >= 'A' && key <= 'Z')
    {
        key = key - 'A' + 'a';
    }
    game.keys[key] = true;
    if (key == 27)
    {
        game.saveScore();
        game.state = State::Menu;
        std::fill(game.keys, game.keys + 256, false);
        return;
    }
    if (game.state == State::Menu)
    {
        if (key == 'w')
        {
            game.menuChoice = (game.menuChoice + 4) % 5;
        }
        if (key == 's')
        {
            game.menuChoice = (game.menuChoice + 1) % 5;
        }
        if (key == 13)
        {
            if (game.menuChoice == 0)
            {
                game.start();
            }
            else if (game.menuChoice == 1)
            {
                game.state = State::Lab;
            }
            else if (game.menuChoice == 2)
            {
                game.state = State::Controls;
            }
            else if (game.menuChoice == 3)
            {
                game.state = State::HighScore;
            }
            else
            {
                glutLeaveMainLoop();
            }
        }
        glutPostRedisplay();
        return;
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
    if (key == 13 && (game.state == State::GameOver || game.state == State::Victory ||
                      game.state == State::Pause))
    {
        game.start();
    }
    if (key == 'v')
    {
        renderer.visibility = Visibility((int(renderer.visibility) + 1) % 3);
    }
    if (key == 'h')
    {
        renderer.shading = Shading((int(renderer.shading) + 1) % 3);
    }
    if (key == 'b')
    {
        renderer.backface = !renderer.backface;
    }
    if (key == 'o')
    {
        renderer.perspective = !renderer.perspective;
    }
    if (key == 'i')
    {
        renderer.normals = !renderer.normals;
    }
    if (key == 'l')
    {
        renderer.lightDirection = transform3D(renderer.lightDirection, rotateZ(0.45));
        renderer.lightDirection.z = -renderer.lightDirection.z;
    }
    if (key == '+' || key == '-')
    {
        models.rebuild(std::clamp(models.steps + (key == '+' ? 2 : -2), 6, 24));
    }
    if (key == 'j')
    {
        game.objectLimit = std::max(3, game.objectLimit - 1);
    }
    if (key == 'k')
    {
        game.objectLimit = std::min(24, game.objectLimit + 1);
    }
    if (key == 'c')
    {
        game.bernstein = !game.bernstein;
    }
    if (key == 'r')
    {
        int width = renderer.image.width == 640 ? 800 : renderer.image.width == 800 ? 960 : 640;
        renderer.image = FrameBuffer(width, width * 9 / 16);
        renderer.focal = width * 0.65;
    }
    if (game.state == State::Lab)
    {
        lab.key(key);
    }
    glutPostRedisplay();
}
void keyboardUp(unsigned char key, int, int)
{
    if (key >= 'A' && key <= 'Z')
    {
        key = key - 'A' + 'a';
    }
    game.keys[key] = false;
}
void special(int key, int x, int y)
{
    if (game.state == State::Menu)
    {
        if (key == GLUT_KEY_UP)
        {
            keyboard('w', x, y);
        }
        if (key == GLUT_KEY_DOWN)
        {
            keyboard('s', x, y);
        }
        return;
    }
    if (key == GLUT_KEY_LEFT)
    {
        keyboard('a', x, y);
    }
    if (key == GLUT_KEY_RIGHT)
    {
        keyboard('d', x, y);
    }
    if (key == GLUT_KEY_UP)
    {
        keyboard('w', x, y);
    }
    if (key == GLUT_KEY_DOWN)
    {
        keyboard('s', x, y);
    }
}
void specialUp(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT)
    {
        keyboardUp('a', x, y);
    }
    if (key == GLUT_KEY_RIGHT)
    {
        keyboardUp('d', x, y);
    }
    if (key == GLUT_KEY_UP)
    {
        keyboardUp('w', x, y);
    }
    if (key == GLUT_KEY_DOWN)
    {
        keyboardUp('s', x, y);
    }
}
void timer(int)
{
    auto now = std::chrono::steady_clock::now();
    double dt = std::chrono::duration<double>(now - previousTime).count();
    previousTime = now;
    animationTime += std::min(dt, 0.05);
    game.update(dt);
    fpsElapsed += dt;
    fpsFrames++;
    if (fpsElapsed >= 0.5)
    {
        fps = fpsFrames / fpsElapsed;
        fpsFrames = 0;
        fpsElapsed = 0;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}
int main(int argc, char **argv)
{
    models.rebuild(12);
    game.loadScore();
    for (int index = 1; index < argc; index++)
    {
        std::string argument = argv[index];
        if (argument == "--smoke")
        {
            smoke = true;
        }
        if (argument == "--headless")
        {
            drawFrame();
            renderer.image.savePPM("menu.ppm");
            game.start();
            game.spawn(EntityKind::Asteroid);
            game.spawn(EntityKind::Enemy);
            game.spawn(EntityKind::Energy);
            game.spawn(EntityKind::Gate);
            game.entities[0].position = {-3, 9, 0.6};
            game.entities[1].position = {2.8, 12, 1.3};
            game.entities[2].position = {-1, 7, -0.1};
            game.entities[3].position = {3, 24, 0};
            drawFrame();
            renderer.image.savePPM("game.ppm");
            game.level = 3;
            drawFrame();
            renderer.image.savePPM("boss.ppm");
            game.state = State::Lab;
            for (int group = 1; group <= 4; group++)
            {
                lab.group = group;
                lab.draw(renderer, models, 0);
                renderer.image.savePPM("lab" + std::to_string(group) + ".ppm");
            }
            return 0;
        }
    }
    glutInit(&argc, argv);                       // Đọc cấu hình thư viện và khởi tạo hệ cửa sổ.
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // Hai buffer màu, không yêu cầu depth buffer GPU.
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("SPACE ODYSSEY 3D - CPU Graphics Lab");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(special);
    glutSpecialUpFunc(specialUp);
    previousTime = std::chrono::steady_clock::now();
    glutTimerFunc(16, timer, 0);
    glutMainLoop(); // FreeGLUT điều phối callback, thuật toán dựng hình ở C++.
    return 0;
}
