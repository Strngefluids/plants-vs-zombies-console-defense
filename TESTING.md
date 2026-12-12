# Pengujian Versi Final

## Kompilasi program utama

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp queue.cpp multilist.cpp game.cpp -o pvz
```

## Kompilasi dan jalankan pengujian otomatis

```bash
g++ -std=c++11 -Wall -Wextra -pedantic tests/test_final.cpp queue.cpp multilist.cpp game.cpp -o test_pvz
./test_pvz
```

Di Windows, nama output dapat diganti menjadi `test_pvz.exe`, lalu jalankan `./test_pvz.exe` atau `test_pvz.exe` sesuai terminal.

## Kasus yang diperiksa

1. Queue mengeluarkan zombie sesuai FIFO.
2. Penanaman Sunflower mengurangi Sun sesuai biaya.
3. HP Sunflower berkurang ketika diserang zombie dan tanaman dihapus ketika HP habis.
4. Sunflower menghasilkan Sun setiap akhir giliran.
5. Penanaman Peashooter memakai biaya Sun yang ditentukan.
6. Peashooter menyerang zombie dan dapat mengalahkannya.
7. Upgrade Peashooter mengubah level, HP, damage, dan jumlah Sun.
8. Jadwal kemunculan zombie berikutnya tetap tersimpan dalam Queue.

Pengujian otomatis memeriksa operasi Queue, atribut Multi Linked List, pengurangan HP, produksi Sun, upgrade, dan jadwal kemunculan zombie. Pengujian menu secara interaktif tetap perlu dilakukan sebelum demo.
