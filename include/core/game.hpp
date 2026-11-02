#ifndef GAME_HPP
#define GAME_HPP

#include "gameplay.hpp"
#include "history.hpp"
#include "main_menu.hpp"
#include "paused_menu.hpp"

/* Inicialização das variáveis */
void initializeGame(Game& game, char* filenames[], std::ofstream& logFile);
void initializeButtons(GameButtons& buttons, Assets& assets);

void readOrders(Orders& orders, char* filename);
void readHistory(History& history, char* filename);

/* Processamento da lógica do jogo */
void processGame(Game& game);

/* Destruição das variáveis */
void destroyGame(Game& game);

#endif
