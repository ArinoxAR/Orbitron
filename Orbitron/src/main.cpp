// main.cpp

#include "game.hpp"

int main()
{
    InitWindow(1280, 720, "Orbitron");
    InitAudioDevice();
	SetMasterVolume(1.0f);
    Orbitron::Game game;

    if (game.initialize())
    {
        while (!WindowShouldClose() && game.is_running())
        {
            float dt = GetFrameTime();
            game.poll_input();
            game.update(dt);
            game.draw();
        }
    }

    game.shutdown();
    CloseWindow();
    return 0;
}
