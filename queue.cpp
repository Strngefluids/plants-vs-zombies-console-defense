#include "queue.h"

#include <iostream>
#include <new>

using namespace std;

void createQueue(Queue& Q) {
    Q.front = nullptr;
    Q.rear = nullptr;
}

bool isEmpty(const Queue& Q) {
    return Q.front == nullptr;
}

ZombieNode* alokasiZombie(const Zombie& Z) {
    ZombieNode* P = new (nothrow) ZombieNode;
    if (P != nullptr) {
        P->info = Z;
        P->next = nullptr;
    }
    return P;
}

void dealokasiZombie(ZombieNode* P) {
    delete P;
}

void enqueue(Queue& Q, const Zombie& Z) {
    ZombieNode* P = alokasiZombie(Z);
    if (P == nullptr) {
        cout << "Memori untuk zombie tidak cukup.\n";
        return;
    }

    if (isEmpty(Q)) {
        Q.front = P;
        Q.rear = P;
    } else {
        Q.rear->next = P;
        Q.rear = P;
    }
}

bool dequeue(Queue& Q, Zombie& Z) {
    if (isEmpty(Q)) {
        return false;
    }

    ZombieNode* P = Q.front;
    Z = P->info;
    Q.front = P->next;

    if (Q.front == nullptr) {
        Q.rear = nullptr;
    }

    dealokasiZombie(P);
    return true;
}

bool frontQueue(const Queue& Q, Zombie& Z) {
    if (isEmpty(Q)) {
        return false;
    }

    Z = Q.front->info;
    return true;
}

void viewQueue(const Queue& Q) {
    if (isEmpty(Q)) {
        cout << "Antrean zombie kosong.\n";
        return;
    }

    ZombieNode* P = Q.front;
    int nomor = 1;

    cout << "\n=== JADWAL ZOMBIE DALAM QUEUE ===\n";
    while (P != nullptr) {
        cout << nomor++ << ". ID: " << P->info.idZombie
             << " | Nama: " << P->info.namaZombie
             << " | HP: " << P->info.hp
             << " | Damage: " << P->info.damage
             << " | Lane: " << P->info.barisTarget
             << " | Muncul pada giliran: " << P->info.giliranMuncul << '\n';
        P = P->next;
    }
}

void dealokasiQueue(Queue& Q) {
    while (!isEmpty(Q)) {
        ZombieNode* P = Q.front;
        Q.front = P->next;
        dealokasiZombie(P);
    }
    Q.rear = nullptr;
}
