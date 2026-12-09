# Plants vs. Zombies: Console Defense

Simulasi sederhana berbasis console menggunakan C++ untuk Tugas Besar Struktur Data. Program mereplikasi sebagian mekanik **Zombie Wave & Lawn Lanes** dari Plants vs. Zombies dengan arena 3 jalur dan pengelolaan zombie serta tanaman menggunakan ADT yang diimplementasikan secara manual.

## Anggota Kelompok

Isi bagian ini sesuai data kelompok yang sebenarnya sebelum repository dikumpulkan.

| No. | Nama | NIM |
|---:|---|---|
| 1 | [Nama Anggota 1] | [NIM] |
| 2 | [Nama Anggota 2] | [NIM] |
| 3 | [Nama Anggota 3, jika ada] | [NIM] |

## Fitur Program

1. Menampilkan arena permainan 3 Lane (0-2) dan 7 kolom (0-6).
2. Menampilkan antrean zombie yang belum memasuki arena.
3. Menampilkan zombie yang sedang aktif.
4. Menanam Peashooter pada Lane dan kolom yang dipilih.
5. Menggali atau menghapus Peashooter dari arena.
6. Memproses serangan tanaman dan pergerakan zombie setiap giliran.
7. Memeriksa kondisi menang dan kalah.

## Struktur Data

1. **Queue (struktur data linier):** menyimpan zombie yang belum memasuki arena dengan prinsip FIFO (*First In, First Out*).
2. **Multi Linked List (struktur data nonlinier):** menyimpan Lane sebagai parent dan Peashooter sebagai child pada masing-masing Lane.

Node Queue dan Multi Linked List dibuat dan dikelola secara manual menggunakan pointer. Program tidak menggunakan `std::queue`, `std::list`, atau `std::vector` untuk menggantikan implementasi ADT.

## Aturan Permainan

- Arena terdiri dari 3 Lane (0-2) dan 7 kolom (0-6).
- Kolom 0 adalah rumah; kolom 6 adalah titik awal zombie.
- Peashooter hanya dapat ditanam pada kolom 1-5.
- Setiap petak hanya dapat ditempati satu Peashooter.
- Setiap Peashooter memiliki damage tetap sebesar 20.
- Mekanik Sun, biaya penanaman, upgrade, dan HP tanaman tidak diterapkan dalam simulasi.
- Zombie yang belum muncul disimpan dalam Queue.
- Hanya satu zombie aktif di arena pada satu waktu.
- Jika belum ada zombie aktif, pada akhir giliran zombie terdepan dari Queue muncul di kolom 6.
- Semua Peashooter pada Lane yang sama dan berada di sebelah kiri zombie menyerang sebelum zombie bergerak.
- Jika HP zombie menjadi 0 atau kurang, zombie dikalahkan.
- Jika zombie masih hidup, zombie bergerak satu kolom ke kiri.
- Jika zombie memasuki petak tanaman, tanaman tersebut dimakan dan dihapus.
- Pemain kalah jika zombie mencapai kolom 0.
- Pemain menang jika Queue kosong dan tidak ada zombie aktif.

## Susunan File

| File | Keterangan |
|---|---|
| `data.h` | Definisi tipe data Zombie |
| `queue.h`, `queue.cpp` | ADT Queue dan operasi primitifnya |
| `multilist.h`, `multilist.cpp` | ADT Multi Linked List dan operasi primitifnya |
| `game.h`, `game.cpp` | Aturan permainan dan subprogram mekanik |
| `main.cpp` | Menu interaksi console |

## Persyaratan

- Compiler C++ yang mendukung C++11 atau lebih baru.
- Contoh compiler: `g++`.

## Cara Kompilasi dan Menjalankan

Jalankan perintah berikut dari direktori proyek.

### Linux / macOS / terminal yang mendukung g++

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp queue.cpp multilist.cpp game.cpp -o pvz
./pvz
```

### Windows PowerShell

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp queue.cpp multilist.cpp game.cpp -o pvz.exe
.\pvz.exe
```

## Skenario Pengujian yang Disarankan

1. Pilih menu untuk melihat antrean dan pastikan zombie awal tampil.
2. Tanam Peashooter pada Lane 0 kolom 1.
3. Akhiri giliran dan amati zombie yang muncul serta perubahan HP-nya.
4. Uji penggalian tanaman.
5. Coba menanam pada kolom 0 atau 6, dan coba menanam dua kali pada petak yang sama untuk menguji validasi.
6. Biarkan zombie bergerak sampai mencapai rumah untuk menguji kondisi kalah.
7. Kalahkan seluruh zombie untuk menguji kondisi menang.

## Catatan

Jumlah zombie, nilai HP, dan Lane tujuan pada program merupakan data skenario simulasi untuk pengujian, bukan klaim statistik resmi dari game asli. Laporan akhir harus disesuaikan dengan implementasi dan hasil pengujian yang benar-benar dilakukan kelompok.
