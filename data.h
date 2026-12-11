#ifndef DATA_H
#define DATA_H

#include <string>
using std::string;

// Data zombie sebelum muncul dan ketika sedang aktif di arena.
struct Zombie {
    int idZombie;
    string namaZombie;
    int hp;
    int damage;
    int barisTarget;
    int kolom;
    int giliranMuncul;
};

#endif
