#ifndef DATA_H
#define DATA_H

#include <string>
using std::string;

// Data zombie yang disimpan di Queue dan digunakan saat zombie aktif.
struct Zombie {
    int idZombie;
    string namaZombie;
    int hp;
    int barisTarget;
    int kolom;
};

#endif
