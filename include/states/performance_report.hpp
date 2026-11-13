#ifndef PERFORMANCE_REPORT_HPP
#define PERFORMANCE_REPORT_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializePerformanceReportButtons(Button& button, PerformanceReportAssets& assets);
void processPerformanceReport(Game& game);

/* Funções gráficas */
void initializePerformanceReportAssets(PerformanceReportAssets& assets);
void drawPerformanceReport(const Game& game);
void unloadPerformanceReportAssets(PerformanceReportAssets& assets);

#endif