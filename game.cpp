#include "game.h"

#include <iostream>
#include <limits>

using namespace std;

void inisialisasiGame(GameState& game) {
    createQueue(game.antreanZombie);
    createMultiList(game.arena);

    game.zombieAktif = Zombie{0, "", 0, 0, -1, -1, 0};
    game.adaZombieAktif = false;
    game.giliran = 1;
    game.nextPlantId = 1;
    game.sun = 100;
    game.gameSelesai = false;
    game.menang = false;

    // Membentuk tiga Lane sebagai parent Multi Linked List.
    insertLane(game.arena, 0);
    insertLane(game.arena, 1);
    insertLane(game.arena, 2);

    // Data zombie simulasi: ID, HP, damage, lane, kolom awal, giliran muncul.
    Zombie Z;

    Z.idZombie = 1;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 40;
    Z.damage = 20;
    Z.barisTarget = 0;
    Z.kolom = -1;
    Z.giliranMuncul = 1;
    enqueue(game.antreanZombie, Z);

    Z.idZombie = 2;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 60;
    Z.damage = 25;
    Z.barisTarget = 1;
    Z.kolom = -1;
    Z.giliranMuncul = 3;
    enqueue(game.antreanZombie, Z);

    Z.idZombie = 3;
    Z.namaZombie = "Conehead Zombie";
    Z.hp = 80;
    Z.damage = 25;
    Z.barisTarget = 2;
    Z.kolom = -1;
    Z.giliranMuncul = 5;
    enqueue(game.antreanZombie, Z);

    Z.idZombie = 4;
    Z.namaZombie = "Normal Zombie";
    Z.hp = 100;
    Z.damage = 25;
    Z.barisTarget = 0;
    Z.kolom = -1;
    Z.giliranMuncul = 7;
    enqueue(game.antreanZombie, Z);
}

void tampilkanStatusPemain(const GameState& game) {
    cout << "\nSun tersedia: " << game.sun
         << " | Giliran: " << game.giliran << '\n';
}

void tampilkanZombieAktif(const GameState& game) {
    cout << "\n=== STATUS ZOMBIE AKTIF ===\n";
    if (!game.adaZombieAktif) {
        cout << "Belum ada zombie aktif di arena.\n";
        return;
    }

    cout << "ID: " << game.zombieAktif.idZombie << '\n'
         << "Nama: " << game.zombieAktif.namaZombie << '\n'
         << "HP: " << game.zombieAktif.hp << '\n'
         << "Damage: " << game.zombieAktif.damage << '\n'
         << "Lane: " << game.zombieAktif.barisTarget << '\n'
         << "Kolom: " << game.zombieAktif.kolom << '\n';
}

bool tanamTanaman(GameState& game, int jenis, int nomorLane, int kolom) {
    if (nomorLane < 0 || nomorLane > 2 || kolom < 1 || kolom > 5) {
        cout << "Gagal: posisi Lane atau kolom tidak valid.\n";
        return false;
    }

    LaneNode* lane = searchLane(game.arena, nomorLane);
    if (searchPlant(lane, kolom) != nullptr) {
        cout << "Gagal: petak tersebut sudah ditempati tanaman.\n";
        return false;
    }

    string namaPlant;
    int hp = 0;
    int damage = 0;
    int sunCost = 0;
    int sunProduction = 0;

    // Jenis 1 adalah Sunflower, jenis 2 adalah Peashooter.
    if (jenis == 1) {
        namaPlant = "Sunflower";
        hp = 80;
        sunCost = 50;
        sunProduction = 25;
    } else if (jenis == 2) {
        namaPlant = "Peashooter";
        hp = 100;
        damage = 20;
        sunCost = 100;
    } else {
        cout << "Gagal: jenis tanaman tidak tersedia.\n";
        return false;
    }

    if (game.sun < sunCost) {
        cout << "Gagal: Sun tidak mencukupi. Biaya " << sunCost
             << ", Sun tersedia " << game.sun << ".\n";
        return false;
    }

    bool berhasil = insertPlant(game.arena, nomorLane, game.nextPlantId,
                                namaPlant, kolom, hp, damage,
                                sunCost, sunProduction);
    if (!berhasil) {
        cout << "Penanaman gagal.\n";
        return false;
    }

    game.sun -= sunCost;
    cout << namaPlant << " berhasil ditanam. ID: " << game.nextPlantId
         << " | HP: " << hp << " | Sun tersisa: " << game.sun << '\n';
    game.nextPlantId++;
    return true;
}

bool galiTanaman(GameState& game, int nomorLane, int kolom) {
    if (nomorLane < 0 || nomorLane > 2 || kolom < 1 || kolom > 5) {
        cout << "Gagal: posisi Lane atau kolom tidak valid.\n";
        return false;
    }

    if (deletePlant(game.arena, nomorLane, kolom)) {
        cout << "Tanaman berhasil digali.\n";
        return true;
    }

    cout << "Tanaman tidak ditemukan pada posisi tersebut.\n";
    return false;
}

bool upgradeTanaman(GameState& game, int nomorLane, int kolom) {
    const int BIAYA_UPGRADE = 50;

    if (nomorLane < 0 || nomorLane > 2 || kolom < 1 || kolom > 5) {
        cout << "Gagal: posisi Lane atau kolom tidak valid.\n";
        return false;
    }

    PlantNode* plant = searchPlant(searchLane(game.arena, nomorLane), kolom);
    if (plant == nullptr) {
        cout << "Upgrade gagal: tanaman tidak ditemukan.\n";
        return false;
    }
    if (plant->namaPlant != "Peashooter") {
        cout << "Upgrade hanya tersedia untuk Peashooter.\n";
        return false;
    }
    if (plant->level >= 3) {
        cout << "Peashooter sudah mencapai level maksimum.\n";
        return false;
    }
    if (game.sun < BIAYA_UPGRADE) {
        cout << "Sun tidak mencukupi untuk upgrade. Biaya: "
             << BIAYA_UPGRADE << ".\n";
        return false;
    }
    if (!upgradePlantData(game.arena, nomorLane, kolom)) {
        cout << "Upgrade gagal.\n";
        return false;
    }

    game.sun -= BIAYA_UPGRADE;
    plant = searchPlant(searchLane(game.arena, nomorLane), kolom);
    cout << "Upgrade berhasil. Level: " << plant->level
         << " | HP: " << plant->hp
         << " | Damage: " << plant->damage
         << " | Sun tersisa: " << game.sun << '\n';
    return true;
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
    while (plant != nullptr) {
        // Peashooter menyerang jika berada di kiri zombie pada Lane yang sama.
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

    // Zombie hanya muncul jika jadwalnya sudah tiba dan belum ada zombie aktif.
    if (!game.adaZombieAktif) {
        Zombie zombieBerikutnya;
        bool adaDalamAntrean = frontQueue(game.antreanZombie, zombieBerikutnya);

        if (adaDalamAntrean && zombieBerikutnya.giliranMuncul <= game.giliran) {
            dequeue(game.antreanZombie, game.zombieAktif);
            game.zombieAktif.kolom = 6;
            game.adaZombieAktif = true;
            cout << game.zombieAktif.namaZombie << " (ID "
                 << game.zombieAktif.idZombie << ") muncul di Lane "
                 << game.zombieAktif.barisTarget << ", kolom 6.\n";
        } else if (adaDalamAntrean) {
            cout << "Belum ada zombie yang dijadwalkan muncul pada giliran ini.\n";
        }
    }

    if (game.adaZombieAktif) {
        // Tanaman menyerang sebelum zombie bergerak atau menyerang tanaman.
        int totalDamage = hitungTotalDamage(game);
        cout << "Total damage tanaman pada Lane "
             << game.zombieAktif.barisTarget << ": " << totalDamage << '\n';

        game.zombieAktif.hp -= totalDamage;
        cout << "HP zombie setelah diserang: " << game.zombieAktif.hp << '\n';

        if (game.zombieAktif.hp <= 0) {
            cout << "Zombie ID " << game.zombieAktif.idZombie
                 << " berhasil dikalahkan.\n";
            game.adaZombieAktif = false;
        } else {
            int kolomTujuan = game.zombieAktif.kolom - 1;

            if (kolomTujuan == 0) {
                game.zombieAktif.kolom = 0;
                game.gameSelesai = true;
                game.menang = false;
                cout << "Zombie berhasil mencapai rumah. PEMAIN KALAH!\n";
                return;
            }

            LaneNode* lane = searchLane(game.arena, game.zombieAktif.barisTarget);
            PlantNode* tanamanPenghalang = searchPlant(lane, kolomTujuan);

            if (tanamanPenghalang != nullptr) {
                int idTanaman = tanamanPenghalang->idPlant;
                string namaTanaman = tanamanPenghalang->namaPlant;

                updatePlantHP(game.arena, game.zombieAktif.barisTarget,
                              kolomTujuan, game.zombieAktif.damage);
                tanamanPenghalang = searchPlant(
                    searchLane(game.arena, game.zombieAktif.barisTarget), kolomTujuan);

                cout << "Zombie menyerang " << namaTanaman << " ID " << idTanaman
                     << ". HP tanaman tersisa: " << tanamanPenghalang->hp << '\n';

                if (tanamanPenghalang->hp <= 0) {
                    deletePlant(game.arena, game.zombieAktif.barisTarget,
                                kolomTujuan);
                    cout << "Tanaman hancur dan dihapus dari arena.\n";
                }
            } else {
                game.zombieAktif.kolom = kolomTujuan;
                cout << "Zombie bergerak ke kolom "
                     << game.zombieAktif.kolom << ".\n";
            }
        }
    }

    // Kondisi menang diperiksa setelah proses serangan dan pergerakan selesai.
    if (!game.adaZombieAktif && isEmpty(game.antreanZombie)) {
        game.gameSelesai = true;
        game.menang = true;
        cout << "Semua zombie telah dikalahkan. PEMAIN MENANG!\n";
        return;
    }

    // Sun bertambah di akhir giliran: pendapatan dasar + produksi Sunflower.
    int produksiSunflower = hitungProduksiSun(game.arena);
    int pendapatanSun = 25 + produksiSunflower;
    game.sun += pendapatanSun;
    cout << "Pendapatan Sun: " << pendapatanSun
         << " (dasar 25 + produksi tanaman " << produksiSunflower
         << "). Total Sun: " << game.sun << '\n';

    game.giliran++;
}

void bebaskanMemori(GameState& game) {
    dealokasiQueue(game.antreanZombie);
    dealokasiMultiList(game.arena);
}

void tampilkanMenu() {
    cout << "\n========= PLANTS VS. ZOMBIES =========\n";
    cout << "1. Lihat Arena\n";
    cout << "2. Lihat Antrean Zombie\n";
    cout << "3. Lihat Zombie Aktif\n";
    cout << "4. Tanam Tanaman\n";
    cout << "5. Gali Tanaman\n";
    cout << "6. Upgrade Peashooter\n";
    cout << "7. Akhiri Giliran\n";
    cout << "0. Keluar\n";
    cout << "======================================\n";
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
