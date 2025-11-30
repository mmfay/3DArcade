// menu.h
#pragma once
#include "game_screens.h"

struct MenuState {
    int selectedIndex;
};

void InitMenu(MenuState &menu);
void UpdateMenu(MenuState &menu, GameScreen &currentScreen, bool &running);
void DrawMenu(const MenuState &menu, int screenWidth, int screenHeight);
