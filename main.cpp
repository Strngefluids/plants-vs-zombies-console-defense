#include "game.h"
#include <iostream>

using namespace std;

int main() {
    GameState game;
    inisialisasiGame(game);

    cout << "Selamat datang di Plants vs. Zombies: Console Defense!\n";
    cout << "Kalahkan semua zombie sebelum mereka mencapai rumah.\n";
    cout << "Peashooter memberikan 20 damage setiap giliran.\n";

    int pilihan;
    do {
        if (game.gameSelesai) {
            break;
        }

        tampilkanMenu();
        pilihan = inputAngka("Pilih menu: ");

        switch (pilihan) {
            case 1:
                traversalArena(game.arena, game.zombieAktif.barisTarget, game.zombieAktif.kolom, game.adaZombieAktif);
                tampilkanZombieAktif(game);
                break;

            case 2:
                viewQueue(game.antreanZombie);
                break;

            case 3:
                tampilkanZombieAktif(game);
                break;

            case 4: {
                int lane = inputAngka("Masukkan Lane (0-2): ");
                int kolom = inputAngka("Masukkan kolom (1-5): ");
                tanamPeashooter(game, lane, kolom);
                break;
            }

            case 5: {
                int lane = inputAngka("Masukkan Lane tanaman (0-2): ");
                int kolom = inputAngka("Masukkan kolom tanaman (1-5): ");
                galiTanaman(game, lane, kolom);
                break;
            }

            case 6:
                prosesGiliran(game);
                if (!game.gameSelesai) {
                    traversalArena(game.arena, game.zombieAktif.barisTarget, game.zombieAktif.kolom, game.adaZombieAktif);
                    tampilkanZombieAktif(game);
                }
                break;

            case 0:
                cout << "Anda keluar dari permainan.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia. Silakan pilih kembali.\n";
        }
    } while (pilihan != 0 && !game.gameSelesai);

    if (game.gameSelesai) {
        if (game.menang) {
            cout << "\n=== SELAMAT, ANDA MENANG! ===\n";
        } else {
            cout << "\n=== PERMAINAN BERAKHIR: KALAH ===\n";
        }
    }

    bebaskanMemori(game);
    cout << "Memori Queue dan Multi Linked List telah dibebaskan.\n";
    cout << "Terima kasih sudah bermain.\n";
    return 0;
}
