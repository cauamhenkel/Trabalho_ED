#ifndef HISTORY_HPP
#define HISTORY_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializeHystoryButtons(Button buttons[], HistoryAssets& assets);
void processHistory(Game& game);

/* Funções gráficas */
void initializeHistoryAssets(HistoryAssets& assets);
void drawHistory(const Game& game);
void unloadHistoryAssets(HistoryAssets& assets);

/* Funções auxiliares lógicas */
void sortHistory(History& hist, std::ofstream& logFile);

#endif
