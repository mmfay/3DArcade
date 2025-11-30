// menu.cpp
#include "raylib.h"
#include "menu.h"

void InitMenu(MenuState &menu) {
    menu.selectedIndex = 0;
}

void UpdateMenu(MenuState &menu, GameScreen &currentScreen, bool &running) {
    const int menuCount = 2; // PONG, EXIT

    // Move selection up/down
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        menu.selectedIndex++;
        if (menu.selectedIndex >= menuCount) menu.selectedIndex = 0;
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        menu.selectedIndex--;
        if (menu.selectedIndex < 0) menu.selectedIndex = menuCount - 1;
    }

    // Activate selected item
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        if (menu.selectedIndex == 0) {
            currentScreen = SCREEN_PONG;
        } else if (menu.selectedIndex == 1) {
            currentScreen = SCREEN_EXIT;
            running = false;
        }
    }
}

void DrawMenu(const MenuState &menu, int screenWidth, int screenHeight) {
    const char* menuItems[] = { "PONG", "EXIT" };
    const int menuCount = 2;

    ClearBackground(BLACK);

    DrawText("MINI ARCADE", 260, 60, 40, RAYWHITE);
    DrawText("Use UP/DOWN (or W/S) and ENTER", 200, 120, 20, GRAY);

    for (int i = 0; i < menuCount; i++) {
        bool selected = (i == menu.selectedIndex);
        Color color   = selected ? YELLOW : LIGHTGRAY;
        int fontSize  = selected ? 30 : 24;

        const char* label = menuItems[i];
        int textWidth = MeasureText(label, fontSize);
        int x = (screenWidth - textWidth) / 2;
        int y = 200 + i * 50;

        DrawText(label, x, y, fontSize, color);
    }
}
