#ifndef DATA_H
#define DATA_H
#include <string>
using std::string;

struct Zombie {
    int idZombie;
    string namaZombie;
    int hp;
    int damage;
    int barisTarget;
    int kolom;
};
#endif
