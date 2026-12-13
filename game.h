#ifndef GAME_H
#define GAME_H

#include "queue.h"
#include "multilist.h"

struct GameState {
    Queue antreanZombie;
    MultiList arena;
    Zombie zombieAktif;
    bool adaZombieAktif;
    int giliran;
    int nextPlantId;
    bool gameSelesai;
    bool menang;
};

void inisialisasiGame(GameState& game);
void tampilkanZombieAktif(const GameState& game);
bool tanamPeashooter(GameState& game, int nomorLane, int kolom);
bool galiTanaman(GameState& game, int nomorLane, int kolom);
int hitungTotalDamage(const GameState& game);
void prosesGiliran(GameState& game);
void bebaskanMemori(GameState& game);
void tampilkanMenu();
int inputAngka(const string& pesan);

#endif
