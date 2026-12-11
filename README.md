# Plants vs. Zombies: Console Defense

Simulasi permainan berbasis console menggunakan C++ untuk Tugas Besar Struktur Data. Program mengadaptasi mekanik **Zombie Wave & Lawn Lanes** dari Plants vs. Zombies dengan dua ADT yang dibuat secara manual menggunakan pointer: Queue dan Multi Linked List.

## Fitur Program

1. Menampilkan arena permainan yang terdiri dari 3 Lane dan 7 kolom.
2. Menampilkan antrean zombie beserta HP, damage, Lane tujuan, dan jadwal kemunculan.
3. Menampilkan status zombie yang sedang aktif.
4. Menanam Sunflower dan Peashooter dengan validasi posisi dan biaya Sun.
5. Menggali atau menghapus tanaman dari arena.
6. Menghitung serangan Peashooter terhadap zombie di Lane yang sama.
7. Mengurangi HP tanaman ketika diserang zombie dan menghapus tanaman ketika HP mencapai nol.
8. Menghasilkan Sun dari pendapatan dasar dan Sunflower.
9. Melakukan upgrade Peashooter.
10. Memeriksa kondisi menang dan kalah.

## Struktur Data yang Digunakan

### 1. Queue (Linier)

Queue menyimpan zombie yang belum memasuki arena. Pengelolaan dilakukan berdasarkan prinsip FIFO (*First In, First Out*). Operasi utamanya meliputi `createQueue`, `isEmpty`, `enqueue`, `dequeue`, `frontQueue`, `viewQueue`, dan `dealokasiQueue`.

### 2. Multi Linked List (Nonlinier)

Multi Linked List menghubungkan Lane sebagai parent dengan daftar Plant sebagai child. Setiap Lane mempunyai child list sendiri untuk menyimpan tanaman pada kolom tertentu. Operasi utamanya meliputi `insertLane`, `searchLane`, `insertPlant`, `searchPlant`, `searchPlantById`, `updatePlantHP`, `upgradePlantData`, `deletePlant`, dan `traversalArena`.

Node dialokasikan dan dibebaskan secara manual. Program tidak menggunakan `std::queue`, `std::list`, atau `std::vector` untuk menggantikan implementasi ADT.

## Aturan Permainan

- Arena terdiri dari Lane 0-2 dan kolom 0-6.
- Kolom 0 adalah rumah dan kolom 6 adalah titik kemunculan zombie.
- Tanaman hanya dapat ditempatkan pada kolom 1-5, dan satu petak hanya dapat diisi satu tanaman.
- Pemain memulai permainan dengan 100 Sun.
- Pada akhir giliran, pemain memperoleh 25 Sun sebagai pendapatan dasar ditambah produksi dari setiap Sunflower.
- Sunflower: biaya 50 Sun, HP 80, damage 0, produksi 25 Sun per giliran.
- Peashooter: biaya 100 Sun, HP 100, damage awal 20.
- Upgrade Peashooter: biaya 50 Sun, menambah 20 HP dan 10 damage. Level maksimum adalah 3.
- Zombie memiliki HP, damage, Lane tujuan, posisi kolom, dan giliran kemunculan.
- Zombie dalam Queue muncul mengikuti FIFO dan jadwal giliran. Hanya satu zombie yang aktif di arena pada satu waktu.
- Peashooter pada Lane yang sama dan di sebelah kiri zombie menyerang sebelum zombie melakukan aksi.
- Jika zombie mencapai tanaman pada kolom berikutnya, zombie menyerang tanaman tersebut dan tetap berada di kolomnya sampai tanaman hancur.
- Pemain kalah jika zombie mencapai kolom 0.
- Pemain menang jika Queue kosong dan tidak ada zombie aktif.

Nilai HP, damage, biaya Sun, produksi Sun, dan jadwal kemunculan merupakan parameter simulasi yang ditentukan untuk program, bukan klaim nilai resmi dari game asli.

## Susunan File

| File | Keterangan |
|---|---|
| `data.h` | Tipe data Zombie |
| `queue.h`, `queue.cpp` | ADT Queue |
| `multilist.h`, `multilist.cpp` | ADT Multi Linked List |
| `game.h`, `game.cpp` | Aturan permainan dan subprogram mekanik |
| `main.cpp` | Menu dan interaksi pengguna |
| `tests/test_final.cpp` | Pengujian operasi dan mekanik |
| `TESTING.md` | Petunjuk pengujian |

## Cara Kompilasi dan Menjalankan

Gunakan compiler C++ yang mendukung C++11 atau lebih baru.

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp queue.cpp multilist.cpp game.cpp -o pvz
./pvz
```

Windows PowerShell:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp queue.cpp multilist.cpp game.cpp -o pvz.exe
./pvz.exe
```

## Pengujian

Lihat `TESTING.md` untuk kompilasi pengujian otomatis:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic tests/test_final.cpp queue.cpp multilist.cpp game.cpp -o test_pvz
./test_pvz
```

## Anggota Kelompok

Lengkapi nama dan NIM berdasarkan data kelompok sebenarnya.

| No. | Nama | NIM |
|---:|---|---|
| 1 | [Nama Anggota 1] | [NIM] |
| 2 | [Nama Anggota 2] | [NIM] |
| 3 | [Nama Anggota 3 jika ada] | [NIM] |
