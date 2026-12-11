#include "game.h"

#include <iostream>

using namespace std;

int main() {
    GameState game;
    inisialisasiGame(game);

    cout << "PLANTS VS. ZOMBIES: CONSOLE DEFENSE\n";
    cout << "Pertahankan rumah dengan Sunflower dan Peashooter.\n";
    cout << "Sun awal: 100. Pendapatan dasar: 25 Sun setiap giliran.\n";

    int pilihan = -1;
    while (pilihan != 0 && !game.gameSelesai) {
        tampilkanStatusPemain(game);
        tampilkanMenu();
        pilihan = inputAngka("Pilih menu: ");

        if (pilihan == 1) {
            traversalArena(game.arena, game.zombieAktif.barisTarget,
                           game.zombieAktif.kolom, game.adaZombieAktif);
        } else if (pilihan == 2) {
            viewQueue(game.antreanZombie);
        } else if (pilihan == 3) {
            tampilkanZombieAktif(game);
        } else if (pilihan == 4) {
            cout << "\nJenis tanaman:\n";
            cout << "1. Sunflower  - biaya 50, HP 80, produksi 25 Sun/giliran\n";
            cout << "2. Peashooter - biaya 100, HP 100, damage 20\n";
            int jenis = inputAngka("Pilih jenis tanaman: ");
            int lane = inputAngka("Masukkan Lane (0-2): ");
            int kolom = inputAngka("Masukkan kolom (1-5): ");
            tanamTanaman(game, jenis, lane, kolom);
        } else if (pilihan == 5) {
            int lane = inputAngka("Masukkan Lane tanaman (0-2): ");
            int kolom = inputAngka("Masukkan kolom tanaman (1-5): ");
            galiTanaman(game, lane, kolom);
        } else if (pilihan == 6) {
            int lane = inputAngka("Masukkan Lane Peashooter (0-2): ");
            int kolom = inputAngka("Masukkan kolom Peashooter (1-5): ");
            upgradeTanaman(game, lane, kolom);
        } else if (pilihan == 7) {
            prosesGiliran(game);
            if (!game.gameSelesai) {
                traversalArena(game.arena, game.zombieAktif.barisTarget,
                               game.zombieAktif.kolom, game.adaZombieAktif);
            }
        } else if (pilihan == 0) {
            cout << "Anda keluar dari permainan.\n";
        } else {
            cout << "Pilihan tidak tersedia. Silakan pilih kembali.\n";
        }
    }

    if (game.gameSelesai) {
        if (game.menang) {
            cout << "\n=== SELAMAT, ANDA MENANG! ===\n";
        } else {
            cout << "\n=== PERMAINAN BERAKHIR: KALAH ===\n";
        }
    }

    bebaskanMemori(game);
    cout << "Memori Queue dan Multi Linked List telah dibebaskan.\n";
    return 0;
}
