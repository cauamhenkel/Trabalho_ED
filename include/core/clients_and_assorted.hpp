#ifndef CLIENTS_ASSORTED
#define CLIENTS_ASSORTED

#include "common.hpp"
#include "queue.hpp"
#include "static_array.hpp"
#include "avl.hpp"
#include "hash.hpp"


void moveNextClientToCurrent(Queue& q, CurrentClients& curr, int index);

void generateClientOrder(Client& c, Orders& avl, int code);

std::mt19937 seedAvlGenerator(unsigned int seed);

void generateQueueOfClients(Queue& q, std::mt19937& rng, std::uniform_int_distribution<int> patienceRange, int quantity, Orders& avl, HashMap& map);

void addRandomClientToQueue(Queue& q, std::mt19937& rng, std::uniform_int_distribution<int> treeRange, std::uniform_int_distribution<int> patienceRange, Orders& avl, HashMap& map);

void removeClientFromCurrentClients(Queue& q, CurrentClients& curr, int clientIndex);

#endif