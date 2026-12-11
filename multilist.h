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
    PlantNode* nextPlant;
};
struct LaneNode { int nomorLane; PlantNode* firstPlant; LaneNode* nextLane; };
struct MultiList { LaneNode* firstLane; };
void createMultiList(MultiList& L);
bool isEmptyMultiList(const MultiList& L);
LaneNode* alokasiLane(int nomorLane);
PlantNode* alokasiPlant(int idPlant, int kolom, int hp, int damage);
void dealokasiLane(LaneNode* P);
void dealokasiPlant(PlantNode* P);
void insertLane(MultiList& L, int nomorLane);
LaneNode* searchLane(const MultiList& L, int nomorLane);
PlantNode* searchPlant(LaneNode* L, int kolom);
bool insertPlant(MultiList& L, int nomorLane, int idPlant, int kolom, int hp, int damage);
bool updatePlantHP(MultiList& L, int nomorLane, int kolom, int damageSerangan);
bool deletePlant(MultiList& L, int nomorLane, int kolom);
void traversalArena(const MultiList& L, int zombieLane = -1, int zombieKolom = -1, bool adaZombieAktif = false);
void dealokasiMultiList(MultiList& L);
#endif
