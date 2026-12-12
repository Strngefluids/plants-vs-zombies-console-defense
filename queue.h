#ifndef QUEUE_H
#define QUEUE_H

#include "data.h"

struct ZombieNode {
    Zombie info;
    ZombieNode* next;
};

struct Queue {
    ZombieNode* front;
    ZombieNode* rear;
};

// Operasi primitif Queue.
void createQueue(Queue& Q);
bool isEmpty(const Queue& Q);
ZombieNode* alokasiZombie(const Zombie& Z);
void dealokasiZombie(ZombieNode* P);
void enqueue(Queue& Q, const Zombie& Z);
bool dequeue(Queue& Q, Zombie& Z);
bool frontQueue(const Queue& Q, Zombie& Z);
void viewQueue(const Queue& Q);
void dealokasiQueue(Queue& Q);

#endif
