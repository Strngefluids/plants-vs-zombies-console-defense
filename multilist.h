#ifndef MULTILIST_H
#define MULTILIST_H

#include <string>
using std::string;

struct PlantNode {
    int idPlant;
    string namaPlant;
    int kolom;
    int hp;
    int damage;
    int sunCost;
    int sunProduction;
    int level;
    PlantNode* nextPlant;
};

struct LaneNode {
    int nomorLane;
    PlantNode* firstPlant;
    LaneNode* nextLane;
};

struct MultiList {
    LaneNode* firstLane;
};

// Operasi primitif Multi Linked List.
void createMultiList(MultiList& L);
bool isEmptyMultiList(const MultiList& L);
LaneNode* alokasiLane(int nomorLane);
PlantNode* alokasiPlant(int idPlant, const string& namaPlant,
                        int kolom, int hp, int damage,
                        int sunCost, int sunProduction);
void dealokasiLane(LaneNode* P);
void dealokasiPlant(PlantNode* P);
void insertLane(MultiList& L, int nomorLane);
LaneNode* searchLane(const MultiList& L, int nomorLane);
PlantNode* searchPlant(LaneNode* L, int kolom);
PlantNode* searchPlantById(const MultiList& L, int idPlant);
bool insertPlant(MultiList& L, int nomorLane, int idPlant,
                  const string& namaPlant, int kolom, int hp,
                  int damage, int sunCost, int sunProduction);
bool updatePlantHP(MultiList& L, int nomorLane, int kolom,
                   int damageSerangan);
bool upgradePlantData(MultiList& L, int nomorLane, int kolom);
int hitungProduksiSun(const MultiList& L);
bool deletePlant(MultiList& L, int nomorLane, int kolom);
void traversalArena(const MultiList& L, int zombieLane = -1,
                    int zombieKolom = -1, bool adaZombieAktif = false);
void dealokasiMultiList(MultiList& L);

#endif
