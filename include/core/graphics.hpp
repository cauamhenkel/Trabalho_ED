#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include "gameplay.hpp"
#include "main_menu.hpp"
#include "paused_menu.hpp"

void initializeAssets(Assets& assets);
void initializeGeneralAssets(GeneralAssets& assets);

void drawGame(const Game& game);
void drawCursor(const GameState& state, const HandTool& tool, const GeneralAssets& assets);

void unloadAssets(Assets& assets);
void unloadGeneralAssets(GeneralAssets& assets);

#endif
