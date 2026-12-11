#include "game.h"
#include <iostream>
#include <limits>
using namespace std;
void inisialisasiGame(GameState& game) {
    createQueue(game.antreanZombie); createMultiList(game.arena);
    game.zombieAktif = Zombie{0, "", 0, 0, -1, -1};
    game.adaZombieAktif = false; game.giliran = 1; game.nextPlantId = 1;
    game.gameSelesai = false; game.menang = false;
    insertLane(game.arena, 0); insertLane(game.arena, 1); insertLane(game.arena, 2);
    Zombie z;
    z.idZombie=1; z.namaZombie="Normal Zombie"; z.hp=40; z.damage=25; z.barisTarget=0; z.kolom=-1; enqueue(game.antreanZombie,z);
    z.idZombie=2; z.namaZombie="Normal Zombie"; z.hp=60; z.damage=25; z.barisTarget=1; z.kolom=-1; enqueue(game.antreanZombie,z);
    z.idZombie=3; z.namaZombie="Normal Zombie"; z.hp=80; z.damage=25; z.barisTarget=2; z.kolom=-1; enqueue(game.antreanZombie,z);
}
void tampilkanZombieAktif(const GameState& game) {
    cout << "\n=== ZOMBIE AKTIF ===\n";
    if (!game.adaZombieAktif) cout << "Belum ada zombie aktif.\n";
    else cout << "ID: " << game.zombieAktif.idZombie << " | " << game.zombieAktif.namaZombie
              << " | HP: " << game.zombieAktif.hp << " | Damage: " << game.zombieAktif.damage
              << " | Lane: " << game.zombieAktif.barisTarget << " | Kolom: " << game.zombieAktif.kolom << '\n';
}
bool tanamPeashooter(GameState& game, int lane, int col) {
    if (lane<0 || lane>2 || col<1 || col>5) { cout << "Posisi tidak valid.\n"; return false; }
    if (searchPlant(searchLane(game.arena,lane),col)!=nullptr) { cout << "Petak sudah terisi.\n"; return false; }
    const int HP_AWAL=100, DAMAGE=20;
    if (!insertPlant(game.arena,lane,game.nextPlantId,col,HP_AWAL,DAMAGE)) { cout << "Tanaman gagal dibuat.\n"; return false; }
    cout << "Peashooter berhasil ditanam. ID " << game.nextPlantId << ", HP " << HP_AWAL << ".\n";
    game.nextPlantId++; return true;
}
bool galiTanaman(GameState& game, int lane, int col) {
    if (lane<0 || lane>2 || col<1 || col>5) { cout << "Posisi tidak valid.\n"; return false; }
    if (deletePlant(game.arena,lane,col)) { cout << "Tanaman berhasil digali.\n"; return true; }
    cout << "Tanaman tidak ditemukan.\n"; return false;
}
int hitungTotalDamage(const GameState& game) {
    if (!game.adaZombieAktif) return 0;
    LaneNode* lane=searchLane(game.arena,game.zombieAktif.barisTarget);
    if (lane==nullptr) return 0;
    int total=0; PlantNode* p=lane->firstPlant;
    while (p!=nullptr) { if (p->kolom<game.zombieAktif.kolom) total+=p->damage; p=p->nextPlant; }
    return total;
}
void prosesGiliran(GameState& game) {
    if (game.gameSelesai) return;
    cout << "\n========== GILIRAN " << game.giliran << " ==========\n";
    if (!game.adaZombieAktif) {
        if (isEmpty(game.antreanZombie)) { game.gameSelesai=true; game.menang=true; cout << "PEMAIN MENANG!\n"; return; }
        dequeue(game.antreanZombie,game.zombieAktif); game.zombieAktif.kolom=6; game.adaZombieAktif=true;
        cout << game.zombieAktif.namaZombie << " muncul pada Lane " << game.zombieAktif.barisTarget << ".\n";
    }
    int damage=hitungTotalDamage(game); cout << "Total damage tanaman: " << damage << '\n';
    game.zombieAktif.hp-=damage;
    cout << "HP zombie sekarang: " << game.zombieAktif.hp << '\n';
    if (game.zombieAktif.hp<=0) {
        cout << "Zombie berhasil dikalahkan.\n"; game.adaZombieAktif=false;
        if (isEmpty(game.antreanZombie)) { game.gameSelesai=true; game.menang=true; cout << "PEMAIN MENANG!\n"; return; }
        cout << "Zombie selanjutnya menunggu giliran berikutnya.\n"; game.giliran++; return;
    }
    int targetCol=game.zombieAktif.kolom-1;
    if (targetCol==0) { game.zombieAktif.kolom=0; game.gameSelesai=true; game.menang=false; cout << "Zombie mencapai rumah. PEMAIN KALAH!\n"; return; }
    LaneNode* lane=searchLane(game.arena,game.zombieAktif.barisTarget);
    PlantNode* target=searchPlant(lane,targetCol);
    if (target!=nullptr) {
        updatePlantHP(game.arena,game.zombieAktif.barisTarget,targetCol,game.zombieAktif.damage);
        target=searchPlant(searchLane(game.arena,game.zombieAktif.barisTarget),targetCol);
        cout << "Zombie menyerang tanaman ID " << target->idPlant << ". HP tanaman: " << target->hp << '\n';
        if (target->hp<=0) { deletePlant(game.arena,game.zombieAktif.barisTarget,targetCol); cout << "Tanaman hancur dan dihapus.\n"; }
    } else {
        game.zombieAktif.kolom=targetCol; cout << "Zombie bergerak ke kolom " << targetCol << ".\n";
    }
    game.giliran++;
}
void bebaskanMemori(GameState& game) { dealokasiQueue(game.antreanZombie); dealokasiMultiList(game.arena); }
void tampilkanMenu() {
    cout << "\n===== PLANTS VS. ZOMBIES =====\n1. Lihat Arena\n2. Lihat Antrean Zombie\n3. Lihat Zombie Aktif\n4. Tanam Peashooter\n5. Gali Tanaman\n6. Akhiri Giliran\n0. Keluar\n==============================\n";
}
int inputAngka(const string& pesan) {
    int nilai; while (true) { cout << pesan; if (cin>>nilai) return nilai; cout << "Masukkan angka yang valid.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); }
}
