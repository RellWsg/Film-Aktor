#include "film_aktor.h"
#include <iostream>
#include <string>

using namespace std;

// I.S. Batas bawah angka diketahui.
// F.S. Menghasilkan bilangan bulat sesuai batas atau 0 jika pembacaan gagal.
int bacaAngka(string pesan, int minimum) {
    int nilai = 0;
    do {
        cout << pesan;
        cin >> nilai;
        if (cin && nilai < minimum) {
            cout << "Masukkan angka minimal " << minimum << "." << endl;
        }
    } while (cin && nilai < minimum);

    if (!cin) {
        nilai = 0;
    }
    return nilai;
}

// I.S. LP dan BST sinkron.
// F.S. Film baru dicatat pada keduanya jika ID belum dipakai.
void inputFilm(ListParent &LP, adrBST &root) {
    InfoFilm data;
    data.idFilm = bacaAngka("ID film > ", 1);
    if (cariBST(root, data.idFilm) != Nil) {
        cout << "ID film sudah ada." << endl;
    } else {
        cout << "Judul > ";
        cin >> data.judul;
        data.tahunRilis = bacaAngka("Tahun rilis > ", 1);
        data.jumlahPenonton = bacaAngka("Jumlah penonton > ", 0);
        if (cin) {
            adrFilm p = alokasiFilm(data);
            insertFirstFilm(LP, p);
            insertBST(root, data);
            cout << "Film ditambahkan ke MLL dan BST." << endl;
        }
    }
}

// I.S. LC sudah dibuat.
// F.S. Aktor ditambahkan hanya jika ID belum dipakai.
void inputAktor(ListChild &LC) {
    InfoAktor data;
    data.idAktor = bacaAngka("ID aktor > ", 1);
    if (cariAktor(LC, data.idAktor) != Nil) {
        cout << "ID aktor sudah ada." << endl;
    } else {
        cout << "Nama > ";
        cin >> data.nama;
        data.usia = bacaAngka("Usia > ", 0);
        cout << "Negara > ";
        cin >> data.negara;
        if (cin) {
            adrAktor q = alokasiAktor(data);
            insertLastAktor(LC, q);
            cout << "Aktor ditambahkan." << endl;
        }
    }
}

// I.S. Pilihan 3 untuk tambah, 6 untuk hapus, atau 9 untuk cek.
// F.S. Relasi diproses jika film dan aktor ditemukan.
void menuRelasi(ListParent LP, ListChild LC, int pilihan) {
    int idFilm = bacaAngka("ID film > ", 1);
    int idAktor = bacaAngka("ID aktor > ", 1);
    adrFilm p = cariFilm(LP, idFilm);
    adrAktor q = cariAktor(LC, idAktor);
    adrRelasi r = cariRelasi(p, idAktor);
    if (p == Nil || q == Nil) {
        cout << "Film atau aktor tidak ditemukan." << endl;
    } else if (pilihan == 3) {
        if (r != Nil) {
            cout << "Relasi sudah ada." << endl;
        } else {
            string karakter, peran;
            cout << "Nama karakter > ";
            cin >> karakter;
            cout << "Status peran > ";
            cin >> peran;
            if (cin) {
                r = alokasiRelasi(q, karakter, peran);
                insertLastRelasi(p, r);
                cout << "Relasi ditambahkan." << endl;
            }
        }
    } else if (r == Nil) {
        cout << "Tidak ada relasi." << endl;
    } else if (pilihan == 6) {
        hapusRelasi(p, idAktor);
        cout << "Relasi dihapus." << endl;
    } else {
        cout << q->info.nama << " bermain di " << p->info.judul
             << " sebagai " << r->namaKarakter << " (" << r->statusPeran << ")" << endl;
    }
}

// I.S. Program siap menerima pilihan.
// F.S. Menu tampil dan pilih berisi nomor yang dimasukkan.
void tampilMenu(int &pilih) {
    cout << endl;
    cout << "========== FILM DAN AKTOR ==========" << endl;
    cout << " 1  Tambah film" << endl;
    cout << " 2  Tambah aktor" << endl;
    cout << " 3  Tambah relasi dan peran" << endl;
    cout << " 4  Hapus film" << endl;
    cout << " 5  Hapus aktor" << endl;
    cout << " 6  Hapus relasi" << endl;
    cout << " 7  Cari film dan lihat pemeran" << endl;
    cout << " 8  Cari aktor dan lihat filmografi" << endl;
    cout << " 9  Cek relasi film dan aktor" << endl;
    cout << "10  Semua film dan pemerannya" << endl;
    cout << "11  Semua aktor dan filmnya" << endl;
    cout << "12  Pasangan aktor paling sering tampil bersama" << endl;
    cout << "13  Film dengan minimal 1 juta penonton" << endl;
    cout << "14  Cari film di BST" << endl;
    cout << "15  Traversal dan statistik BST" << endl;
    cout << " 0  Keluar" << endl;
    pilih = bacaAngka("Pilihan > ", 0);
}

// I.S. Nomor pilihan diterima dan struktur data sudah dibuat.
// F.S. Satu operasi menu selesai tanpa mengubah data yang tidak terkait.
void jalankan(int pilih, ListParent &LP, ListChild &LC, adrBST &root) {
    if (pilih == 1) {
        inputFilm(LP, root);
    } else if (pilih == 2) {
        inputAktor(LC);
    } else if (pilih == 3 || pilih == 6 || pilih == 9) {
        menuRelasi(LP, LC, pilih);
    } else if (pilih == 4) {
        int id = bacaAngka("ID film > ", 1);
        if (hapusFilm(LP, root, id)) {
            cout << "Film dan relasinya dihapus." << endl;
        } else {
            cout << "Film tidak ditemukan." << endl;
        }
    } else if (pilih == 5) {
        int id = bacaAngka("ID aktor > ", 1);
        if (hapusAktor(LP, LC, id)) {
            cout << "Aktor dan relasinya dihapus." << endl;
        } else {
            cout << "Aktor tidak ditemukan." << endl;
        }
    } else if (pilih == 7) {
        int id = bacaAngka("ID film > ", 1);
        tampilPemeran(cariFilm(LP, id));
    } else if (pilih == 8) {
        int id = bacaAngka("ID aktor > ", 1);
        tampilFilmografi(LP, cariAktor(LC, id));
    } else if (pilih == 10) {
        semuaFilm(LP);
    } else if (pilih == 11) {
        semuaAktor(LP, LC);
    } else if (pilih == 12) {
        pasanganTeratas(LP, LC);
    } else if (pilih == 13) {
        filmSejuta(LP);
    } else if (pilih == 14) {
        int id = bacaAngka("ID film > ", 1);
        adrBST p = cariBST(root, id);
        if (p != Nil) {
            cetakFilm(p->info);
        } else {
            cout << "Film tidak ditemukan di BST." << endl;
        }
    } else if (pilih == 15) {
        tampilTraversal(root);
        statistikBST(root);
    } else {
        cout << "Pilihan tidak tersedia." << endl;
    }
}

// I.S. ID film baru dan data film tersedia.
// F.S. Film yang sama masuk ke list film dan BST.
void contohFilm(ListParent &LP, adrBST &root, int id, string judul, int tahun, int penonton) {
    InfoFilm film;
    film.idFilm = id;
    film.judul = judul;
    film.tahunRilis = tahun;
    film.jumlahPenonton = penonton;

    adrFilm p = alokasiFilm(film);
    insertFirstFilm(LP, p);
    insertBST(root, film);
}

// I.S. ID aktor baru dan data aktor tersedia.
// F.S. Aktor masuk ke akhir list aktor.
void contohAktor(ListChild &LC, int id, string nama, int usia, string negara) {
    InfoAktor aktor;
    aktor.idAktor = id;
    aktor.nama = nama;
    aktor.usia = usia;
    aktor.negara = negara;

    adrAktor q = alokasiAktor(aktor);
    insertLastAktor(LC, q);
}

// I.S. Film dan aktor sudah ada. Keduanya belum terhubung.
// F.S. Film memiliki satu pemeran tambahan beserta karakter dan status perannya.
void contohRelasi(ListParent LP, ListChild LC, int idFilm, int idAktor, string karakter, string peran) {
    adrFilm p = cariFilm(LP, idFilm);
    adrAktor q = cariAktor(LC, idAktor);
    if (p != Nil && q != Nil) {
        adrRelasi r = alokasiRelasi(q, karakter, peran);
        insertLastRelasi(p, r);
    }
}

// I.S. List film, list aktor, dan BST masih kosong.
// F.S. Tersedia 4 film, 4 aktor, dan 9 relasi fiktif untuk latihan.
void isiDataDummy(ListParent &LP, ListChild &LC, adrBST &root) {
    contohFilm(LP, root, 40, "Arus", 2024, 1000000);
    contohFilm(LP, root, 20, "Sela", 2025, 999999);
    contohFilm(LP, root, 60, "Pulang", 2021, 1000001);
    contohFilm(LP, root, 50, "Senja", 2025, 850000);

    contohAktor(LC, 1, "Ayu", 28, "Indonesia");
    contohAktor(LC, 2, "Bima", 31, "Indonesia");
    contohAktor(LC, 3, "Citra", 27, "Malaysia");
    contohAktor(LC, 4, "Danu", 35, "Indonesia");

    contohRelasi(LP, LC, 40, 1, "Rani", "Utama");
    contohRelasi(LP, LC, 40, 2, "Jati", "Utama");
    contohRelasi(LP, LC, 40, 3, "Ari", "Pendukung");
    contohRelasi(LP, LC, 20, 1, "Ratih", "Utama");
    contohRelasi(LP, LC, 20, 2, "Tio", "Pendukung");
    contohRelasi(LP, LC, 60, 1, "Lia", "Pendukung");
    contohRelasi(LP, LC, 60, 3, "Anin", "Utama");
    contohRelasi(LP, LC, 50, 2, "Fajar", "Utama");
    contohRelasi(LP, LC, 50, 4, "Bayu", "Pendukung");
}

// I.S. Program baru dijalankan dan data belum dimuat.
// F.S. Menu selesai, MLL dan BST sudah dibebaskan.
int main() {
    ListParent LP;
    ListChild LC;
    adrBST rootBST = Nil;
    createList(LP, LC);
    isiDataDummy(LP, LC, rootBST);
    cout << "Data awal tersedia. Pilih 10 untuk melihat film dan pemeran." << endl;
    cout << "Gunakan _ untuk spasi, misalnya Laskar_Pelangi." << endl;
    cout << "Masukkan angka tanpa titik atau koma." << endl;
    int pilih = -1;
    while (cin && pilih != 0) {
        tampilMenu(pilih);
        if (cin && pilih != 0) {
            jalankan(pilih, LP, LC, rootBST);
        }
    }
    bersihkanBST(rootBST);
    bersihkanMLL(LP, LC);
    cout << "Program selesai." << endl;
    return 0;
}
