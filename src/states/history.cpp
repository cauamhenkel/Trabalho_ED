#include "history.hpp"

void sortHistory(History& hist){
    std::ofstream logFile("medicoes.log", std::ios::app);
    Timer t {};
    double loadTime {};

    logFile << "-- Ordenacao do historico (ao acessar Historico) --\n";
    logFile << "Tamanho: " << hist.size << " entradas\n";

    // ordena por pontos
    timer_iniciar(&t);
    hist.sort(false);
    loadTime = timer_parar(&t);
    logFile << "Merge Sort (Por pontuacao): " << loadTime << " s\n";

    // ordena alfabético
    timer_iniciar(&t);
    hist.sort(true);
    loadTime = timer_parar(&t);
    logFile << "Merge Sort (Por ordem alfabetica): " << loadTime << " s\n";
}