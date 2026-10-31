#ifndef CLIENTS_ASSORTED
#define CLIENTS_ASSORTED

#include "common.hpp"

void moveNextClientToCurrent(Queue& q, CurrentClients& curr);

void generateClientOrder(Client& c, const Orders& avl, int code);

std::mt19937 seedAvlGenerator(unsigned int seed);

Queue generateQueueOfClients(std::mt19937 rng, std::uniform_int_distribution<int> patienceRange, int quantity, const Orders& avl);

void addRandomClientToQueue(Queue& q, std::mt19937 rng, std::uniform_int_distribution<int> treeRange, std::uniform_int_distribution<int> patienceRange, const Orders& avl);

void removeClientFromCurrentClients(Queue& q, CurrentClients& curr);

#endif