// main.cpp
#include "raylib.h"
#include "game_screens.h"
#include "menu.h"
#include "pong.h"

int main() {

	// window size
    const int screenWidth  = 800;
    const int screenHeight = 450;
	InitWindow(screenWidth, screenHeight, "Mini Arcade");
    SetTargetFPS(60);

    bool running = true;
    GameScreen currentScreen = SCREEN_MENU;

	// start game at menu screen
    MenuState menu{};
    InitMenu(menu);

	// Pong state (even if it's basically empty right now)
    PongState pong{};
    InitPong(pong, screenWidth, screenHeight);

    while (running && !WindowShouldClose()) {
        
		// Defines what happens based on the screen selected
        switch (currentScreen) {
            case SCREEN_MENU:
                UpdateMenu(menu, currentScreen, running);
                break;

            case SCREEN_PONG:
                // Pong state (even if it's basically empty right now)
				UpdatePong(pong, currentScreen, screenWidth, screenHeight);
				break;

            case SCREEN_EXIT:
                running = false;
                break;
        }

        // ---- DRAW ----
        BeginDrawing();

            switch (currentScreen) {
                case SCREEN_MENU:
                    DrawMenu(menu, screenWidth, screenHeight);
                    break;

                case SCREEN_PONG:
                    // Placeholder draw for future Pong
                    DrawPong(pong, screenWidth, screenHeight);
                    break;

                case SCREEN_EXIT:
                    ClearBackground(BLACK);
                    break;
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
