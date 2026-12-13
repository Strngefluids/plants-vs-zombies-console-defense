#include "game.h"
#include <iostream>
#include <limits>

using namespace std;

void inisialisasiGame(GameState& game) {
    createQueue(game.antreanZombie);
    createMultiList(game.arena);

    game.adaZombieAktif = false;
    game.giliran = 1;
    game.nextPlantId = 1;
    game.gameSelesai = false;
    game.menang = false;

    // Membentuk tiga Lane sebagai parent Multi Linked List.
    insertLane(game.arena, 0);
    insertLane(game.arena, 1);
    insertLane(game.arena, 2);

    // Data zombie contoh. Nilai HP dan Lane adalah skenario simulasi.
    Zombie Z;

    Z.idZombie = 1;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 40;
    Z.barisTarget = 0;
    Z.kolom = -1;
    enqueue(game.antreanZombie, Z);

    Z.idZombie = 2;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 60;
    Z.barisTarget = 1;
    Z.kolom = -1;
    enqueue(game.antreanZombie, Z);

    Z.idZombie = 3;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 80;
    Z.barisTarget = 2;
    Z.kolom = -1;
    enqueue(game.antreanZombie, Z);

    Z.idZombie = 4;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 100;
    Z.barisTarget = 0;
    Z.kolom = -1;
    enqueue(game.antreanZombie, Z);
}

void tampilkanZombieAktif(const GameState& game) {
    cout << "\n=== STATUS ZOMBIE AKTIF ===\n";
    if (!game.adaZombieAktif) {
        cout << "Belum ada zombie aktif di arena.\n";
    } else {
        cout << "ID: " << game.zombieAktif.idZombie << '\n';
        cout << "Nama: " << game.zombieAktif.namaZombie << '\n';
        cout << "HP: " << game.zombieAktif.hp << '\n';
        cout << "Lane: " << game.zombieAktif.barisTarget << '\n';
        cout << "Kolom: " << game.zombieAktif.kolom << '\n';
    }
}

bool tanamPeashooter(GameState& game, int nomorLane, int kolom) {
    if (nomorLane < 0 || nomorLane > 2) {
        cout << "Gagal: Lane harus berada pada rentang 0 sampai 2.\n";
        return false;
    }

    if (kolom < 1 || kolom > 5) {
        cout << "Gagal: Tanaman hanya dapat ditanam pada kolom 1 sampai 5.\n";
        return false;
    }

    LaneNode* lane = searchLane(game.arena, nomorLane);
    if (lane == nullptr) {
        cout << "Gagal: Lane tidak ditemukan.\n";
        return false;
    }

    if (searchPlant(lane, kolom) != nullptr) {
        cout << "Gagal: Petak tersebut sudah ditempati tanaman.\n";
        return false;
    }

    const int DAMAGE_PEASHOOTER = 20;
    bool berhasil = insertPlant(game.arena, nomorLane, game.nextPlantId,
                                 kolom, DAMAGE_PEASHOOTER);
    if (berhasil) {
        cout << "Peashooter berhasil ditanam. ID tanaman: "
             << game.nextPlantId << '\n';
        game.nextPlantId++;
    } else {
        cout << "Penanaman gagal karena alokasi memori tidak berhasil.\n";
    }
    return berhasil;
}

bool galiTanaman(GameState& game, int nomorLane, int kolom) {
    if (nomorLane < 0 || nomorLane > 2 || kolom < 1 || kolom > 5) {
        cout << "Gagal: Posisi Lane atau kolom tidak valid.\n";
        return false;
    }

    bool berhasil = deletePlant(game.arena, nomorLane, kolom);
    if (berhasil) {
        cout << "Peashooter pada Lane " << nomorLane
             << ", kolom " << kolom << " berhasil digali.\n";
    } else {
        cout << "Tidak ditemukan tanaman pada posisi tersebut.\n";
    }
    return berhasil;
}

int hitungTotalDamage(const GameState& game) {
    if (!game.adaZombieAktif) {
        return 0;
    }

    LaneNode* lane = searchLane(game.arena, game.zombieAktif.barisTarget);
    if (lane == nullptr) {
        return 0;
    }

    int totalDamage = 0;
    PlantNode* plant = lane->firstPlant;

    // Peashooter menyerang zombie pada Lane yang sama apabila tanaman
    // berada di sebelah kiri zombie (kolom tanaman < kolom zombie).
    while (plant != nullptr) {
        if (plant->kolom < game.zombieAktif.kolom) {
            totalDamage += plant->damage;
        }
        plant = plant->nextPlant;
    }

    return totalDamage;
}

void prosesGiliran(GameState& game) {
    if (game.gameSelesai) {
        return;
    }

    cout << "\n========== GILIRAN " << game.giliran << " ==========\n";

    // Jika belum ada zombie aktif, ambil zombie paling depan dari Queue.
    if (!game.adaZombieAktif) {
        if (isEmpty(game.antreanZombie)) {
            game.gameSelesai = true;
            game.menang = true;
            cout << "Semua zombie telah dikalahkan. PEMAIN MENANG!\n";
            return;
        }

        dequeue(game.antreanZombie, game.zombieAktif);
        game.zombieAktif.kolom = 6;
        game.adaZombieAktif = true;

        cout << game.zombieAktif.namaZombie << " (ID "
             << game.zombieAktif.idZombie << ") muncul di Lane "
             << game.zombieAktif.barisTarget << ", kolom 6.\n";
    }

    // Tanaman menyerang lebih dahulu sebelum zombie bergerak.
    int damage = hitungTotalDamage(game);
    cout << "Total damage Peashooter pada Lane "
         << game.zombieAktif.barisTarget << ": " << damage << '\n';

    if (damage > 0) {
        game.zombieAktif.hp -= damage;
        cout << "HP zombie setelah diserang: " << game.zombieAktif.hp << '\n';
    } else {
        cout << "Tidak ada Peashooter yang dapat menyerang zombie ini.\n";
    }

    // Jika HP zombie habis, zombie dikalahkan dan tidak bergerak.
    if (game.zombieAktif.hp <= 0) {
        cout << "Zombie ID " << game.zombieAktif.idZombie
             << " berhasil dikalahkan!\n";
        game.adaZombieAktif = false;

        if (isEmpty(game.antreanZombie)) {
            game.gameSelesai = true;
            game.menang = true;
            cout << "Antrean kosong dan tidak ada zombie aktif. PEMAIN MENANG!\n";
            return;
        }

        cout << "Zombie berikutnya akan muncul pada giliran selanjutnya.\n";
        game.giliran++;
        return;
    }

    // Zombie yang masih hidup bergerak satu kolom ke kiri.
    game.zombieAktif.kolom--;
    cout << "Zombie bergerak ke kolom " << game.zombieAktif.kolom << ".\n";

    // Zombie mencapai rumah jika masuk ke kolom 0.
    if (game.zombieAktif.kolom <= 0) {
        game.zombieAktif.kolom = 0;
        game.gameSelesai = true;
        game.menang = false;
        cout << "Zombie berhasil mencapai rumah. PEMAIN KALAH!\n";
        return;
    }

    // Jika zombie memasuki petak tanaman, tanaman dimakan dan dihapus.
    LaneNode* lane = searchLane(game.arena, game.zombieAktif.barisTarget);
    if (lane != nullptr && searchPlant(lane, game.zombieAktif.kolom) != nullptr) {
        deletePlant(game.arena, game.zombieAktif.barisTarget,
                    game.zombieAktif.kolom);
        cout << "Zombie memakan Peashooter pada kolom "
             << game.zombieAktif.kolom << ". Tanaman dihapus.\n";
    }

    game.giliran++;
}

void bebaskanMemori(GameState& game) {
    dealokasiQueue(game.antreanZombie);
    dealokasiMultiList(game.arena);
}

void tampilkanMenu() {
    cout << "\n========== PLANTS VS. ZOMBIES ==========" << '\n';
    cout << "1. Lihat Arena\n";
    cout << "2. Lihat Antrean Zombie\n";
    cout << "3. Lihat Zombie Aktif\n";
    cout << "4. Tanam Peashooter\n";
    cout << "5. Gali Tanaman\n";
    cout << "6. Akhiri Giliran\n";
    cout << "0. Keluar\n";
    cout << "========================================\n";
}

int inputAngka(const string& pesan) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            return nilai;
        }

        cout << "Input harus berupa angka. Silakan coba lagi.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
