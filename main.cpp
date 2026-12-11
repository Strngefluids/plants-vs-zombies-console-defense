#include "game.h"
#include <iostream>
using namespace std;
int main() {
    GameState game; inisialisasiGame(game);
    cout << "Plants vs. Zombies: Console Defense\nTanam Peashooter dan kalahkan zombie.\n";
    int pilihan= -1;
    while (pilihan!=0 && !game.gameSelesai) {
        tampilkanMenu(); pilihan=inputAngka("Pilih menu: ");
        if (pilihan==1) traversalArena(game.arena,game.zombieAktif.barisTarget,game.zombieAktif.kolom,game.adaZombieAktif);
        else if (pilihan==2) viewQueue(game.antreanZombie);
        else if (pilihan==3) tampilkanZombieAktif(game);
        else if (pilihan==4) { int l=inputAngka("Lane (0-2): "); int c=inputAngka("Kolom (1-5): "); tanamPeashooter(game,l,c); }
        else if (pilihan==5) { int l=inputAngka("Lane (0-2): "); int c=inputAngka("Kolom (1-5): "); galiTanaman(game,l,c); }
        else if (pilihan==6) { prosesGiliran(game); traversalArena(game.arena,game.zombieAktif.barisTarget,game.zombieAktif.kolom,game.adaZombieAktif); }
        else if (pilihan==0) cout << "Keluar dari permainan.\n";
        else cout << "Pilihan tidak tersedia.\n";
    }
    if (game.gameSelesai) cout << (game.menang?"\nSELAMAT, ANDA MENANG!\n":"\nPERMAINAN BERAKHIR: KALAH\n");
    bebaskanMemori(game); return 0;
}
