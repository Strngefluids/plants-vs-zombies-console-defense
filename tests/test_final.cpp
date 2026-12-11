#include "../game.h"

#include <cassert>
#include <iostream>

using namespace std;

void testQueueFIFO() {
    Queue Q;
    createQueue(Q);
    assert(isEmpty(Q));

    Zombie a = {1, "Zombie A", 40, 20, 0, -1, 1};
    Zombie b = {2, "Zombie B", 60, 20, 1, -1, 3};
    enqueue(Q, a);
    enqueue(Q, b);

    Zombie front;
    assert(frontQueue(Q, front));
    assert(front.idZombie == 1);

    Zombie keluar;
    assert(dequeue(Q, keluar));
    assert(keluar.idZombie == 1);
    assert(dequeue(Q, keluar));
    assert(keluar.idZombie == 2);
    assert(isEmpty(Q));
    dealokasiQueue(Q);
}

void testPlantHealthAndSunProduction() {
    GameState game;
    inisialisasiGame(game);

    // Sunflower berharga 50 Sun dan memiliki HP awal 80.
    assert(tanamTanaman(game, 1, 0, 5));
    assert(game.sun == 50);

    PlantNode* sunflower = searchPlant(searchLane(game.arena, 0), 5);
    assert(sunflower != nullptr);
    assert(sunflower->hp == 80);
    assert(sunflower->sunCost == 50);
    assert(sunflower->sunProduction == 25);

    // Sun yang tersisa belum cukup untuk membeli Peashooter.
    assert(!tanamTanaman(game, 2, 1, 1));
    assert(game.sun == 50);

    // Zombie pertama menyerang Sunflower pada kolom 5.
    prosesGiliran(game);
    sunflower = searchPlant(searchLane(game.arena, 0), 5);
    assert(sunflower != nullptr);
    assert(sunflower->hp == 60); // HP 80 dikurangi damage zombie 20.
    assert(game.sun == 100);     // Pendapatan dasar 25 + Sunflower 25.

    // Tiga serangan tambahan menghabiskan HP Sunflower.
    prosesGiliran(game);
    prosesGiliran(game);
    prosesGiliran(game);
    assert(searchPlant(searchLane(game.arena, 0), 5) == nullptr);

    bebaskanMemori(game);
}

void testPeashooterUpgradeAndZombieSchedule() {
    GameState game;
    inisialisasiGame(game);

    // Peashooter membutuhkan 100 Sun, memiliki HP 100 dan damage 20.
    assert(tanamTanaman(game, 2, 0, 1));
    assert(game.sun == 0);

    PlantNode* pea = searchPlant(searchLane(game.arena, 0), 1);
    assert(pea != nullptr);
    assert(pea->hp == 100);
    assert(pea->damage == 20);
    assert(pea->sunCost == 100);
    assert(searchPlantById(game.arena, pea->idPlant) == pea);

    // Dua giliran serangan Peashooter mengalahkan zombie pertama (HP 40).
    prosesGiliran(game);
    prosesGiliran(game);
    assert(!game.adaZombieAktif);
    assert(game.giliran == 3);
    assert(game.sun == 50);

    // Upgrade menambah 20 HP dan 10 damage dengan biaya 50 Sun.
    assert(upgradeTanaman(game, 0, 1));
    pea = searchPlant(searchLane(game.arena, 0), 1);
    assert(pea != nullptr);
    assert(pea->level == 2);
    assert(pea->hp == 120);
    assert(pea->damage == 30);
    assert(game.sun == 0);

    // Zombie kedua dijadwalkan muncul pada giliran ke-3.
    Zombie nextZombie;
    assert(frontQueue(game.antreanZombie, nextZombie));
    assert(nextZombie.idZombie == 2);
    assert(nextZombie.giliranMuncul == 3);

    prosesGiliran(game);
    assert(game.adaZombieAktif);
    assert(game.zombieAktif.idZombie == 2);
    assert(game.zombieAktif.barisTarget == 1);

    bebaskanMemori(game);
}

void testVictoryCondition() {
    GameState game;
    createQueue(game.antreanZombie);
    createMultiList(game.arena);
    insertLane(game.arena, 0);
    insertLane(game.arena, 1);
    insertLane(game.arena, 2);

    game.zombieAktif = Zombie{0, "", 0, 0, -1, -1, 0};
    game.adaZombieAktif = false;
    game.giliran = 1;
    game.nextPlantId = 1;
    game.sun = 100;
    game.gameSelesai = false;
    game.menang = false;

    Zombie lastZombie = {99, "Last Zombie", 40, 10, 0, -1, 1};
    enqueue(game.antreanZombie, lastZombie);
    insertPlant(game.arena, 0, 1, "Peashooter", 1, 100, 20, 100, 0);
    insertPlant(game.arena, 0, 2, "Peashooter", 2, 100, 20, 100, 0);

    prosesGiliran(game);
    assert(game.gameSelesai);
    assert(game.menang);
    assert(!game.adaZombieAktif);
    assert(isEmpty(game.antreanZombie));

    bebaskanMemori(game);
}

void testDefeatCondition() {
    GameState game;
    createQueue(game.antreanZombie);
    createMultiList(game.arena);
    insertLane(game.arena, 0);
    insertLane(game.arena, 1);
    insertLane(game.arena, 2);

    game.zombieAktif = Zombie{0, "", 0, 0, -1, -1, 0};
    game.adaZombieAktif = false;
    game.giliran = 1;
    game.nextPlantId = 1;
    game.sun = 100;
    game.gameSelesai = false;
    game.menang = false;

    Zombie strongZombie = {100, "Strong Zombie", 200, 20, 0, -1, 1};
    enqueue(game.antreanZombie, strongZombie);

    while (!game.gameSelesai) {
        prosesGiliran(game);
    }

    assert(game.gameSelesai);
    assert(!game.menang);
    assert(game.zombieAktif.kolom == 0);

    bebaskanMemori(game);
}

int main() {
    testQueueFIFO();
    testPlantHealthAndSunProduction();
    testPeashooterUpgradeAndZombieSchedule();
    testVictoryCondition();
    testDefeatCondition();

    cout << "Semua pengujian Queue, Multi Linked List, HP tanaman, Sun, "
         << "upgrade, jadwal zombie, menang, dan kalah berhasil.\n";
    return 0;
}
