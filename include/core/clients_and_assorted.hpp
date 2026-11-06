#ifndef CLIENTS_ASSORTED
#define CLIENTS_ASSORTED

#include "common.hpp"
#include "queue.hpp"
#include "avl.hpp"
#include "hash.hpp"


void moveNextClientToCurrent(Queue& q, Client curr[], int index);

void generateClientOrder(Client& c, Orders& avl, int code);

std::mt19937 seedAvlGenerator(unsigned int seed);

void generateQueueOfClients(Queue& q, std::mt19937& rng, std::uniform_int_distribution<int> patienceRange, std::uniform_int_distribution<int> clientAssetsRange, int quantity, Orders& avl, HashMap& map);

void addRandomClientToQueue(Queue& q, std::mt19937& rng, std::uniform_int_distribution<int> treeRange, std::uniform_int_distribution<int> patienceRange, std::uniform_int_distribution<int> clientAssetsRange, Orders& avl, HashMap& map);

void removeClientFromCurrentClients(Queue& q, Client curr[], int clientIndex);


#endif