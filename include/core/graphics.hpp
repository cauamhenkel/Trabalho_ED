#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include "credits.hpp"
#include "gameplay.hpp"
#include "history.hpp"
#include "how_to_play.hpp"
#include "main_menu.hpp"
#include "options.hpp"
#include "paused_menu.hpp"
#include "performance_report.hpp"

void initializeAssets(Assets& assets);
void initializeGeneralAssets(GeneralAssets& assets);

void drawGame(const Game& game);
void drawCursor(const GameState& state, const HandTool& tool, const GeneralAssets& assets);

void unloadAssets(Assets& assets);
void unloadGeneralAssets(GeneralAssets& assets);

#endif
