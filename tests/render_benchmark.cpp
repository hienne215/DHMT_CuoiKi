#include "../game/BasicGame.h"
#include <chrono>
#include <iostream>
int main()
{
    FrameBuffer image(800,450);
    Game game;
    game.start();
    for(int index=0;index<12;index++)
        game.asteroids.push_back({{double(index%5)-2, 5.0+index*2, double(index%3)-1}});
    for(int frame=0;frame<5;frame++) drawGame(image,game);
    auto start=std::chrono::steady_clock::now();
    for(int frame=0;frame<120;frame++) drawGame(image,game);
    double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"800x450, 12 rocks, 120 static CPU frames: "<<seconds<<" s, "
             <<120/seconds<<" CPU FPS\n";
}
