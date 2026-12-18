# Film dan Aktor

Program konsol C++ sebagai Tugas Besar Struktur Data, Topik 10. Program menghubungkan film dengan pemerannya menggunakan Multi Linked List (MLL-01) dan mencari film berdasarkan ID menggunakan Binary Search Tree (BST).

## Menjalankan program

Di Code::Blocks, buka `film_aktor.cbp` dan pilih **Build and Run** (F9).

Untuk kompilasi dengan g++, jalankan perintah berikut dari folder proyek.

~~~sh
g++ -std=c++98 -Wall -Wextra main.cpp film_aktor.cpp -o film_aktor
~~~

Jalankan `film_aktor.exe` di Windows atau `./film_aktor` di Linux dan macOS.

## Mencoba data awal

Setiap kali program dibuka, 4 film, 4 aktor, dan 9 relasi fiktif dimuat kembali. Perubahan hanya berlaku selama program berjalan.

| Menu | Masukan berikutnya | Hasil yang bisa dicek |
| --- | --- | --- |
| 7 | ID film 40 | Pemeran Arus adalah Ayu, Bima, dan Citra. |
| 8 | ID aktor 1 | Filmografi Ayu berurutan dari Pulang (2021), Arus (2024), lalu Sela (2025). |
| 12 | Tanpa input tambahan | Ayu dan Bima serta Ayu dan Citra sama-sama bermain bersama dalam dua film. |
| 13 | Tanpa input tambahan | Arus dan Pulang mencapai minimal satu juta penonton. |
| 15 | Tanpa input tambahan | Traversal in-order menghasilkan ID 20, 40, 50, 60. |

Gunakan garis bawah untuk spasi, misalnya `Laskar_Pelangi`. Ketik jumlah penonton tanpa titik atau koma, misalnya 1000000. Pilih 0 untuk keluar.

## Struktur data

- **MLL-01** menyimpan daftar film dan daftar aktor. Setiap film memiliki daftar relasi yang menunjuk ke aktor. Nama karakter dan status peran tersimpan di tiap relasi.
- **BST** menggunakan ID film sebagai kunci. Saat film ditambahkan atau dihapus, program memperbarui daftar film dan BST.

## Berkas

| Berkas | Isi |
| --- | --- |
| film_aktor.h | Deklarasi tipe data dan fungsi |
| film_aktor.cpp | Operasi MLL, BST, serta pengolahan data film dan aktor |
| main.cpp | Menu, masukan pengguna, dan data awal |
| film_aktor.cbp | Proyek Code::Blocks |
