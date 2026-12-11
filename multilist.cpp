#include "multilist.h"

#include <iostream>
#include <new>

using namespace std;

void createMultiList(MultiList& L) {
    L.firstLane = nullptr;
}

bool isEmptyMultiList(const MultiList& L) {
    return L.firstLane == nullptr;
}

LaneNode* alokasiLane(int nomorLane) {
    LaneNode* P = new (nothrow) LaneNode;
    if (P != nullptr) {
        P->nomorLane = nomorLane;
        P->firstPlant = nullptr;
        P->nextLane = nullptr;
    }
    return P;
}

PlantNode* alokasiPlant(int idPlant, const string& namaPlant,
                        int kolom, int hp, int damage,
                        int sunCost, int sunProduction) {
    PlantNode* P = new (nothrow) PlantNode;
    if (P != nullptr) {
        P->idPlant = idPlant;
        P->namaPlant = namaPlant;
        P->kolom = kolom;
        P->hp = hp;
        P->damage = damage;
        P->sunCost = sunCost;
        P->sunProduction = sunProduction;
        P->level = 1;
        P->nextPlant = nullptr;
    }
    return P;
}

void dealokasiLane(LaneNode* P) {
    delete P;
}

void dealokasiPlant(PlantNode* P) {
    delete P;
}

LaneNode* searchLane(const MultiList& L, int nomorLane) {
    LaneNode* P = L.firstLane;
    while (P != nullptr && P->nomorLane != nomorLane) {
        P = P->nextLane;
    }
    return P;
}

PlantNode* searchPlant(LaneNode* L, int kolom) {
    if (L == nullptr) {
        return nullptr;
    }

    PlantNode* P = L->firstPlant;
    while (P != nullptr && P->kolom != kolom) {
        P = P->nextPlant;
    }
    return P;
}

PlantNode* searchPlantById(const MultiList& L, int idPlant) {
    LaneNode* lane = L.firstLane;
    while (lane != nullptr) {
        PlantNode* plant = lane->firstPlant;
        while (plant != nullptr) {
            if (plant->idPlant == idPlant) {
                return plant;
            }
            plant = plant->nextPlant;
        }
        lane = lane->nextLane;
    }
    return nullptr;
}

void insertLane(MultiList& L, int nomorLane) {
    if (searchLane(L, nomorLane) != nullptr) {
        return;
    }

    LaneNode* P = alokasiLane(nomorLane);
    if (P == nullptr) {
        cout << "Gagal mengalokasikan memori untuk Lane.\n";
        return;
    }

    if (isEmptyMultiList(L) || nomorLane < L.firstLane->nomorLane) {
        P->nextLane = L.firstLane;
        L.firstLane = P;
    } else {
        LaneNode* Q = L.firstLane;
        while (Q->nextLane != nullptr &&
               Q->nextLane->nomorLane < nomorLane) {
            Q = Q->nextLane;
        }
        P->nextLane = Q->nextLane;
        Q->nextLane = P;
    }
}

bool insertPlant(MultiList& L, int nomorLane, int idPlant,
                 const string& namaPlant, int kolom, int hp,
                 int damage, int sunCost, int sunProduction) {
    LaneNode* parent = searchLane(L, nomorLane);
    if (parent == nullptr || searchPlant(parent, kolom) != nullptr) {
        return false;
    }

    PlantNode* P = alokasiPlant(idPlant, namaPlant, kolom, hp,
                                damage, sunCost, sunProduction);
    if (P == nullptr) {
        return false;
    }

    // Child list diurutkan berdasarkan kolom agar mudah ditelusuri.
    if (parent->firstPlant == nullptr || kolom < parent->firstPlant->kolom) {
        P->nextPlant = parent->firstPlant;
        parent->firstPlant = P;
    } else {
        PlantNode* Q = parent->firstPlant;
        while (Q->nextPlant != nullptr && Q->nextPlant->kolom < kolom) {
            Q = Q->nextPlant;
        }
        P->nextPlant = Q->nextPlant;
        Q->nextPlant = P;
    }

    return true;
}

bool updatePlantHP(MultiList& L, int nomorLane, int kolom,
                   int damageSerangan) {
    LaneNode* parent = searchLane(L, nomorLane);
    PlantNode* P = searchPlant(parent, kolom);
    if (P == nullptr) {
        return false;
    }

    P->hp -= damageSerangan;
    return true;
}

bool upgradePlantData(MultiList& L, int nomorLane, int kolom) {
    LaneNode* parent = searchLane(L, nomorLane);
    PlantNode* P = searchPlant(parent, kolom);

    if (P == nullptr || P->namaPlant != "Peashooter" || P->level >= 3) {
        return false;
    }

    P->level++;
    P->hp += 20;
    P->damage += 10;
    return true;
}

int hitungProduksiSun(const MultiList& L) {
    int totalSun = 0;
    LaneNode* lane = L.firstLane;

    while (lane != nullptr) {
        PlantNode* plant = lane->firstPlant;
        while (plant != nullptr) {
            totalSun += plant->sunProduction;
            plant = plant->nextPlant;
        }
        lane = lane->nextLane;
    }

    return totalSun;
}

bool deletePlant(MultiList& L, int nomorLane, int kolom) {
    LaneNode* parent = searchLane(L, nomorLane);
    if (parent == nullptr || parent->firstPlant == nullptr) {
        return false;
    }

    PlantNode* P = parent->firstPlant;
    PlantNode* prev = nullptr;
    while (P != nullptr && P->kolom != kolom) {
        prev = P;
        P = P->nextPlant;
    }

    if (P == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        parent->firstPlant = P->nextPlant;
    } else {
        prev->nextPlant = P->nextPlant;
    }

    dealokasiPlant(P);
    return true;
}

void traversalArena(const MultiList& L, int zombieLane,
                    int zombieKolom, bool adaZombieAktif) {
    cout << "\n================ ARENA ================\n";
    cout << "[R] Rumah [P] Peashooter [S] Sunflower "
         << "[Z] Zombie [X] Spawn\n";

    for (int nomorLane = 0; nomorLane < 3; nomorLane++) {
        LaneNode* lane = searchLane(L, nomorLane);
        cout << "Lane " << nomorLane << " : ";

        for (int kolom = 0; kolom <= 6; kolom++) {
            PlantNode* plant = (lane != nullptr)
                ? searchPlant(lane, kolom) : nullptr;

            if (adaZombieAktif && nomorLane == zombieLane &&
                kolom == zombieKolom) {
                cout << "[Z]";
            } else if (kolom == 0) {
                cout << "[R]";
            } else if (kolom == 6) {
                cout << "[X]";
            } else if (plant != nullptr) {
                cout << (plant->namaPlant == "Sunflower" ? "[S]" : "[P]");
            } else {
                cout << "[ ]";
            }
        }
        cout << '\n';
    }

    LaneNode* lane = L.firstLane;
    while (lane != nullptr) {
        cout << "Lane " << lane->nomorLane << " - Tanaman: ";
        PlantNode* plant = lane->firstPlant;

        if (plant == nullptr) {
            cout << "belum ada";
        }
        while (plant != nullptr) {
            cout << "[ID " << plant->idPlant
                 << ", " << plant->namaPlant
                 << ", kolom " << plant->kolom
                 << ", HP " << plant->hp
                 << ", damage " << plant->damage
                 << ", biaya " << plant->sunCost
                 << ", level " << plant->level << "] ";
            plant = plant->nextPlant;
        }
        cout << '\n';
        lane = lane->nextLane;
    }
    cout << "=======================================\n";
}

void dealokasiMultiList(MultiList& L) {
    LaneNode* lane = L.firstLane;
    while (lane != nullptr) {
        LaneNode* nextLane = lane->nextLane;
        PlantNode* plant = lane->firstPlant;

        while (plant != nullptr) {
            PlantNode* nextPlant = plant->nextPlant;
            dealokasiPlant(plant);
            plant = nextPlant;
        }

        dealokasiLane(lane);
        lane = nextLane;
    }

    L.firstLane = nullptr;
}
