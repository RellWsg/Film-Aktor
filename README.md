# Film dan Aktor

Aplikasi CLI berbahasa C++ untuk mengelola hubungan film, aktor, dan peran memakai **Multi Linked List (MLL-01)**, sekaligus menyediakan indeks pencarian ID film berbasis **Binary Search Tree (BST)**.

- **Mata Kuliah:** Struktur Data — Tugas Besar Tahap 2 (Topik 10)
- **Identitas:** Kelompok MC · Kelas IF-49-09 · S1 Informatika, Universitas Telkom (2026)
- **Anggota:** Robby Hidayat (`103012500106`), Farrel Adi Irfani (`103012500200`)
- **Versi Teruji:** Commit [`5d2ba14`](https://github.com/RellWsg/Film-Aktor/tree/5d2ba14541c5f7e14ff7350add23af7bfdd8acf9)

## Arsitektur Data

Identitas aktor disimpan sekali saja, sedangkan detail karakter dan status peran berada pada setiap node relasi.

| Komponen | Elemen / Atribut Utama | Catatan Operasi |
| --- | --- | --- |
| `ListParent` (Film) | `idFilm`, `judul`, `tahunRilis`, `jumlahPenonton`, `firstRelasi`, `next` | Disisipkan di depan (`insertFirstFilm`) |
| `ListChild` (Aktor) | `idAktor`, `nama`, `usia`, `negara`, `next` | Disisipkan di belakang (`insertLastAktor`), ID unik |
| `Relasi` | `namaKarakter`, `statusPeran`, `child`, `next` | Disisipkan di belakang (`insertLastRelasi`), tanpa duplikasi pasangan ID |
| `BST` | Informasi film, `left`, `right` (kunci `idFilm`) | Disinkronkan saat tambah/hapus film (`hapusFilm`); pengganti simpul dua anak diambil dari ID terkecil subpohon kanan |

## Navigasi Menu

- **Kelola Data (`1`–`6`):** `1` tambah film (MLL & BST) · `2` tambah aktor · `3` tambah relasi dan peran · `4` hapus film (relasi ikut terhapus, aktor tetap tersimpan) · `5` hapus aktor beserta relasinya · `6` putus satu relasi.
- **Telusur & Tampilan (`7`–`11`):** `7` daftar pemeran suatu film · `8` filmografi aktor (urut tahun rilis terawal, lalu ID terkecil) · `9` cek relasi dan peran · `10` semua film dan pemerannya · `11` semua aktor dan filmnya.
- **Analisis & BST (`12`–`15`):** `12` pasangan aktor paling sering main bersama · `13` film dengan minimal `1.000.000` penonton · `14` cari film di BST · `15` traversal (*in-order*, *pre-order*, *post-order*) dan statistik pohon (jumlah simpul, ID min/maks, tinggi).
- **Sesi (`0`):** tutup program dan bebaskan seluruh memori.

## Build & Jalankan

**Lewat Code::Blocks:** buka `film_aktor.cbp`, lalu jalankan **Build and Run** (`F9`).

**Lewat terminal (`g++`):**

```sh
g++ -std=c++98 -Wall -Wextra main.cpp film_aktor.cpp -o film_aktor
./film_aktor
```

*(Pada Windows, jalankan `film_aktor.exe`.)*

**Format input:** ganti spasi pada judul atau nama dengan garis bawah (`_`, contoh: `Biru_Laut`) dan ketik jumlah penonton tanpa titik atau koma (contoh: `1000000`).

## Data Bawaan & Cek Cepat

Saat program dibuka, `isiDataDummy` memuat **4 film**, **4 aktor**, dan **9 relasi** fiktif ke memori sementara (perubahan tidak disimpan setelah keluar). Urutan masuk ID film ke BST adalah `40` (**Arus**, 2024, `1.000.000`), `20` (**Sela**, 2025, `999.999`), `60` (**Pulang**, 2021, `1.000.001`), dan `50` (**Senja**, 2025, `850.000`).

| Menu | Input | Keluaran yang Diharapkan |
| --- | --- | --- |
| `7` | ID film `40` | Ayu (*Rani*), Bima (*Jati*), Citra (*Ari*) |
| `8` | ID aktor `1` | Pulang (2021) → Arus (2024) → Sela (2025) (urutan ID `60, 40, 20`) |
| `12` | — | Ayu & Bima (Arus, Sela) dan Ayu & Citra (Arus, Pulang), masing-masing 2 film |
| `13` | — | Arus (`1.000.000`) dan Pulang (`1.000.001`) |
| `15` | — | *In-order* `20, 40, 50, 60` · *Pre-order* `40, 20, 60, 50` · *Post-order* `20, 50, 60, 40` · 4 simpul, tinggi 2 sisi (3 tingkat), ID `20`–`60` |

## Berkas Proyek

```text
├── film_aktor.h      # Deklarasi struktur data dan prototipe fungsi
├── film_aktor.cpp    # Implementasi MLL-01, BST, dan fungsi pengolahan
├── main.cpp          # Antarmuka menu, pembacaan input, dan isiDataDummy
└── film_aktor.cbp    # Konfigurasi proyek Code::Blocks
```

Setiap subprogram dilengkapi keterangan kondisi awal (`I.S.`) dan kondisi akhir (`F.S.`).
