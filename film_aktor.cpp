#include "film_aktor.h"
#include <iostream>

using namespace std;

// ===== MLL =====

// I.S. Kedua list belum digunakan.
// F.S. List film dan list aktor kosong.
void createList(ListParent &LP, ListChild &LC) {
    LP.first = Nil;
    LC.first = Nil;
}

// I.S. LP sudah dibuat.
// F.S. Menghasilkan alamat film dengan ID yang dicari atau Nil.
adrFilm cariFilm(ListParent LP, int id) {
    adrFilm p = LP.first;
    while (p != Nil && p->info.idFilm != id) {
        p = p->next;
    }
    return p;
}

// I.S. LC sudah dibuat.
// F.S. Menghasilkan alamat aktor dengan ID yang dicari atau Nil.
adrAktor cariAktor(ListChild LC, int id) {
    adrAktor q = LC.first;
    while (q != Nil && q->info.idAktor != id) {
        q = q->next;
    }
    return q;
}

// I.S. Film boleh kosong, idAktor diketahui.
// F.S. Menghasilkan relasi film-aktor yang cocok atau Nil.
adrRelasi cariRelasi(adrFilm film, int idAktor) {
    adrRelasi r = Nil;
    if (film != Nil) {
        r = film->firstRelasi;
    }
    while (r != Nil && r->child->info.idAktor != idAktor) {
        r = r->next;
    }
    return r;
}

// I.S. Data film tersedia.
// F.S. Terbentuk satu elemen film tanpa pemeran dan tanpa penerus.
adrFilm alokasiFilm(InfoFilm data) {
    adrFilm p = new ElmFilm;
    p->info = data;
    p->firstRelasi = Nil;
    p->next = Nil;
    return p;
}

// I.S. Data aktor tersedia.
// F.S. Terbentuk satu elemen aktor dengan next bernilai Nil.
adrAktor alokasiAktor(InfoAktor data) {
    adrAktor q = new ElmAktor;
    q->info = data;
    q->next = Nil;
    return q;
}

// I.S. Aktor ada di list aktor. Karakter dan status peran diketahui.
// F.S. Terbentuk relasi yang menunjuk ke aktor tersebut.
adrRelasi alokasiRelasi(adrAktor aktor, string karakter, string peran) {
    adrRelasi r = new ElmRelasi;
    r->child = aktor;
    r->namaKarakter = karakter;
    r->statusPeran = peran;
    r->next = Nil;
    return r;
}

// I.S. p sudah dialokasikan dan ID film belum ada di LP.
// F.S. p menjadi elemen pertama di LP.
void insertFirstFilm(ListParent &LP, adrFilm p) {
    p->next = LP.first;
    LP.first = p;
}

// I.S. q sudah dialokasikan dan ID aktor belum ada di LC.
// F.S. q menjadi elemen terakhir di LC.
void insertLastAktor(ListChild &LC, adrAktor q) {
    if (LC.first == Nil) {
        LC.first = q;
    } else {
        adrAktor akhir = LC.first;
        while (akhir->next != Nil) {
            akhir = akhir->next;
        }
        akhir->next = q;
    }
}

// I.S. Film ada dan r sudah dialokasikan untuk pemeran baru.
// F.S. r menjadi relasi terakhir pada film tersebut.
void insertLastRelasi(adrFilm film, adrRelasi r) {
    if (film->firstRelasi == Nil) {
        film->firstRelasi = r;
    } else {
        adrRelasi akhir = film->firstRelasi;
        while (akhir->next != Nil) {
            akhir = akhir->next;
        }
        akhir->next = r;
    }
}

// I.S. Film boleh kosong atau memiliki beberapa pemeran.
// F.S. Hanya relasi tujuan yang dihapus. Film dan aktor tetap ada.
bool hapusRelasi(adrFilm film, int idAktor) {
    adrRelasi r = Nil;
    adrRelasi sebelum = Nil;
    if (film != Nil) {
        r = film->firstRelasi;
    }
    while (r != Nil && r->child->info.idAktor != idAktor) {
        sebelum = r;
        r = r->next;
    }
    bool ada = (r != Nil);
    if (ada) {
        if (sebelum == Nil) {
            film->firstRelasi = r->next;
        } else {
            sebelum->next = r->next;
        }
        delete r;
    }
    return ada;
}

// I.S. LP dan LC sudah dibuat.
// F.S. Semua relasi ke aktor diputus sebelum node aktor dibebaskan.
bool hapusAktor(ListParent LP, ListChild &LC, int id) {
    adrAktor q = LC.first;
    adrAktor sebelum = Nil;
    while (q != Nil && q->info.idAktor != id) {
        sebelum = q;
        q = q->next;
    }
    bool ada = (q != Nil);
    if (ada) {
        adrFilm p = LP.first;
        while (p != Nil) {
            hapusRelasi(p, id);
            p = p->next;
        }
        if (sebelum == Nil) {
            LC.first = q->next;
        } else {
            sebelum->next = q->next;
        }
        delete q;
    }
    return ada;
}

// I.S. LP sudah dibuat. Dipanggil oleh pengelola film atau saat keluar.
// F.S. Film yang cocok dan semua relasinya dilepas. Aktor tetap ada.
void hapusFilmMLL(ListParent &LP, int id) {
    adrFilm p = LP.first;
    adrFilm sebelum = Nil;
    while (p != Nil && p->info.idFilm != id) {
        sebelum = p;
        p = p->next;
    }
    if (p != Nil) {
        if (sebelum == Nil) {
            LP.first = p->next;
        } else {
            sebelum->next = p->next;
        }
        while (p->firstRelasi != Nil) {
            adrRelasi r = p->firstRelasi;
            p->firstRelasi = r->next;
            delete r;
        }
        delete p;
    }
}

// I.S. Film boleh kosong.
// F.S. Menghasilkan banyaknya pemeran pada film tersebut.
int jumlahAktor(adrFilm film) {
    int n = 0;
    if (film != Nil) {
        adrRelasi r = film->firstRelasi;
        while (r != Nil) {
            n++;
            r = r->next;
        }
    }
    return n;
}

// I.S. LP sudah dibuat dan ID aktor diketahui.
// F.S. Menghasilkan banyaknya film yang memuat aktor tersebut.
int jumlahFilm(ListParent LP, int idAktor) {
    int n = 0;
    adrFilm p = LP.first;
    while (p != Nil) {
        if (cariRelasi(p, idAktor) != Nil) {
            n++;
        }
        p = p->next;
    }
    return n;
}

// I.S. Program akan berakhir.
// F.S. Semua node film, relasi, dan aktor dibebaskan.
void bersihkanMLL(ListParent &LP, ListChild &LC) {
    while (LP.first != Nil) {
        hapusFilmMLL(LP, LP.first->info.idFilm);
    }
    while (LC.first != Nil) {
        adrAktor q = LC.first;
        LC.first = q->next;
        delete q;
    }
}

// ===== BST =====

// I.S. Data film tersedia.
// F.S. Terbentuk sebuah simpul BST tanpa anak kiri dan kanan.
adrBST alokasiBST(InfoFilm data) {
    adrBST p = new NodeBST;
    p->info = data;
    p->left = Nil;
    p->right = Nil;
    return p;
}

// I.S. root menunjuk BST yang valid atau Nil.
// F.S. Film baru masuk menurut idFilm. ID yang sama diabaikan.
void insertBST(adrBST &root, InfoFilm data) {
    if (root == Nil) {
        root = alokasiBST(data);
    } else if (data.idFilm < root->info.idFilm) {
        insertBST(root->left, data);
    } else if (data.idFilm > root->info.idFilm) {
        insertBST(root->right, data);
    }
}

// I.S. ID film diketahui.
// F.S. Menghasilkan alamat simpul dengan ID tersebut atau Nil.
adrBST cariBST(adrBST root, int id) {
    while (root != Nil && root->info.idFilm != id) {
        if (id < root->info.idFilm) {
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return root;
}

// I.S. BST boleh kosong.
// F.S. Menghasilkan simpul terkiri atau Nil.
adrBST minimumBST(adrBST root) {
    while (root != Nil && root->left != Nil) {
        root = root->left;
    }
    return root;
}

// I.S. BST boleh kosong.
// F.S. Menghasilkan simpul terkanan atau Nil.
adrBST maksimumBST(adrBST root) {
    while (root != Nil && root->right != Nil) {
        root = root->right;
    }
    return root;
}

// I.S. root menunjuk BST yang valid atau Nil.
// F.S. ID tujuan hilang jika ditemukan dan sifat BST tetap berlaku.
void hapusBST(adrBST &root, int id) {
    if (root != Nil) {
        if (id < root->info.idFilm) {
            hapusBST(root->left, id);
        } else if (id > root->info.idFilm) {
            hapusBST(root->right, id);
        } else if (root->left != Nil && root->right != Nil) {
            // Dua anak. Salin seluruh info dari inorder successor.
            adrBST pengganti = minimumBST(root->right);
            root->info = pengganti->info;
            hapusBST(root->right, root->info.idFilm);
        } else {
            // Daun atau satu anak. Teruskan anak yang tersisa.
            adrBST lama = root;
            if (root->left != Nil) {
                root = root->left;
            } else {
                root = root->right;
            }
            delete lama;
        }
    }
}

// I.S. BST boleh kosong.
// F.S. ID dicetak dengan urutan kiri, akar, kanan.
void inOrder(adrBST root) {
    if (root != Nil) {
        inOrder(root->left);
        cout << " " << root->info.idFilm;
        inOrder(root->right);
    }
}

// I.S. BST boleh kosong.
// F.S. ID dicetak dengan urutan akar, kiri, kanan.
void preOrder(adrBST root) {
    if (root != Nil) {
        cout << " " << root->info.idFilm;
        preOrder(root->left);
        preOrder(root->right);
    }
}

// I.S. BST boleh kosong.
// F.S. ID dicetak dengan urutan kiri, kanan, akar.
void postOrder(adrBST root) {
    if (root != Nil) {
        postOrder(root->left);
        postOrder(root->right);
        cout << " " << root->info.idFilm;
    }
}

// I.S. BST boleh kosong.
// F.S. Menghasilkan tinggi dalam sisi. Daun bernilai 0, pohon kosong -1.
int tinggiBST(adrBST root) {
    int tinggi = -1;
    if (root != Nil) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            tinggi = 1 + kiri;
        } else {
            tinggi = 1 + kanan;
        }
    }
    return tinggi;
}

// I.S. BST boleh kosong.
// F.S. Menghasilkan banyaknya simpul termasuk akar.
int jumlahNode(adrBST root) {
    int n = 0;
    if (root != Nil) {
        n = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return n;
}

// I.S. BST sudah dibuat.
// F.S. Seluruh simpul dibebaskan secara post-order dan root kosong.
void bersihkanBST(adrBST &root) {
    if (root != Nil) {
        bersihkanBST(root->left);
        bersihkanBST(root->right);
        delete root;
        root = Nil;
    }
}

// ===== FITUR =====

// I.S. MLL dan BST sinkron.
// F.S. Film dihapus dari keduanya bersama semua relasinya jika ada.
bool hapusFilm(ListParent &LP, adrBST &root, int id) {
    bool ada = (cariBST(root, id) != Nil);
    if (ada) {
        hapusFilmMLL(LP, id);
        hapusBST(root, id);
    }
    return ada;
}

// I.S. Data film tersedia.
// F.S. Informasi film dicetak satu baris.
void cetakFilm(InfoFilm data) {
    cout << "[" << data.idFilm << "] " << data.judul << " ("
         << data.tahunRilis << ") | " << data.jumlahPenonton << " penonton" << endl;
}

// I.S. Data aktor tersedia.
// F.S. Informasi aktor dicetak satu baris.
void cetakAktor(InfoAktor data) {
    cout << "[" << data.idAktor << "] " << data.nama << " | "
         << data.usia << " tahun | " << data.negara << endl;
}

// I.S. r adalah relasi yang valid.
// F.S. Nama karakter dan status perannya dicetak.
void cetakPeran(adrRelasi r) {
    cout << "    Karakter " << r->namaKarakter
         << " (" << r->statusPeran << ")" << endl;
}

// I.S. film adalah hasil pencarian.
// F.S. Menampilkan detail film, jumlah aktor, pemeran, dan tiap peran.
void tampilPemeran(adrFilm film) {
    if (film == Nil) {
        cout << "Film tidak ditemukan." << endl;
    } else {
        cetakFilm(film->info);
        cout << "Jumlah aktor = " << jumlahAktor(film) << endl;
        adrRelasi r = film->firstRelasi;
        while (r != Nil) {
            cout << "  ";
            cetakAktor(r->child->info);
            cetakPeran(r);
            r = r->next;
        }
    }
}

// I.S. a dan b menunjuk dua film.
// F.S. Bernilai benar jika a lebih dulu menurut tahun, lalu ID.
bool lebihAwal(adrFilm a, adrFilm b) {
    if (a->info.tahunRilis == b->info.tahunRilis) {
        return a->info.idFilm < b->info.idFilm;
    } else {
        return a->info.tahunRilis < b->info.tahunRilis;
    }
}

// I.S. terakhir adalah film terakhir yang dicetak, atau Nil untuk pencarian pertama.
// F.S. Menghasilkan film berikutnya milik aktor, atau Nil jika semua sudah dicetak.
adrFilm filmBerikutnya(ListParent LP, int idAktor, adrFilm terakhir) {
    adrFilm p = LP.first;
    adrFilm pilihan = Nil;
    while (p != Nil) {
        if (terakhir == Nil || lebihAwal(terakhir, p)) {
            if (cariRelasi(p, idAktor) != Nil) {
                if (pilihan == Nil || lebihAwal(p, pilihan)) {
                    pilihan = p;
                }
            }
        }
        p = p->next;
    }
    return pilihan;
}

// I.S. LP sudah dibuat dan aktor adalah hasil pencarian.
// F.S. Semua film aktor dicetak dari tahun terlama tanpa mengubah list.
void tampilFilmografi(ListParent LP, adrAktor aktor) {
    if (aktor == Nil) {
        cout << "Aktor tidak ditemukan." << endl;
    } else {
        cetakAktor(aktor->info);
        int id = aktor->info.idAktor;
        cout << "Jumlah film = " << jumlahFilm(LP, id) << endl;
        adrFilm p = filmBerikutnya(LP, id, Nil);
        while (p != Nil) {
            cout << "  ";
            cetakFilm(p->info);
            cetakPeran(cariRelasi(p, id));
            p = filmBerikutnya(LP, id, p);
        }
    }
}

// I.S. LP sudah dibuat.
// F.S. Semua film ditampilkan, termasuk yang belum memiliki pemeran.
void semuaFilm(ListParent LP) {
    adrFilm p = LP.first;
    if (p == Nil) {
        cout << "Belum ada film." << endl;
    }
    while (p != Nil) {
        tampilPemeran(p);
        p = p->next;
    }
}

// I.S. Kedua list sudah dibuat.
// F.S. Semua aktor ditampilkan, termasuk yang belum memiliki film.
void semuaAktor(ListParent LP, ListChild LC) {
    adrAktor q = LC.first;
    if (q == Nil) {
        cout << "Belum ada aktor." << endl;
    }
    while (q != Nil) {
        tampilFilmografi(LP, q);
        q = q->next;
    }
}

// I.S. Dua ID aktor diketahui.
// F.S. Menghasilkan banyak film yang memuat kedua aktor berbeda.
int jumlahBersama(ListParent LP, int idA, int idB) {
    int n = 0;
    adrFilm p = LP.first;
    while (p != Nil && idA != idB) {
        if (cariRelasi(p, idA) != Nil && cariRelasi(p, idB) != Nil) {
            n++;
        }
        p = p->next;
    }
    return n;
}

// I.S. Dua list valid dan tiap pasangan film-aktor unik.
// F.S. Semua pasangan dengan frekuensi bersama tertinggi dicetak sekali.
void pasanganTeratas(ListParent LP, ListChild LC) {
    int maks = 0;
    // Putaran pertama mencari nilai maksimum, kedua mencetak semua seri.
    for (int tahap = 1; tahap <= 2; tahap++) {
        adrAktor a = LC.first;
        while (a != Nil) {
            adrAktor b = a->next;
            while (b != Nil) {
                int n = jumlahBersama(LP, a->info.idAktor, b->info.idAktor);
                if (tahap == 1 && n > maks) {
                    maks = n;
                } else if (tahap == 2 && n == maks && n > 0) {
                    cout << a->info.nama << " [" << a->info.idAktor << "] dan "
                         << b->info.nama << " [" << b->info.idAktor << "]"
                         << " | " << n << " film" << endl;
                }
                b = b->next;
            }
            a = a->next;
        }
    }
    if (maks == 0) {
        cout << "Belum ada pasangan yang bermain bersama." << endl;
    }
}

// I.S. LP sudah dibuat.
// F.S. Film dengan sedikitnya satu juta penonton ditampilkan.
void filmSejuta(ListParent LP) {
    bool ada = false;
    adrFilm p = LP.first;
    while (p != Nil) {
        if (p->info.jumlahPenonton >= 1000000) {
            cetakFilm(p->info);
            ada = true;
        }
        p = p->next;
    }
    if (!ada) {
        cout << "Belum ada film dengan minimal satu juta penonton." << endl;
    }
}

// I.S. BST sudah dibuat.
// F.S. Tiga urutan kunjungan ditampilkan berdasarkan ID film.
void tampilTraversal(adrBST root) {
    if (root != Nil) {
        cout << "In-order   =";
        inOrder(root);
        cout << endl << "Pre-order  =";
        preOrder(root);
        cout << endl << "Post-order =";
        postOrder(root);
        cout << endl;
    }
}

// I.S. BST sudah dibuat.
// F.S. Menampilkan jumlah, minimum, maksimum, dan tinggi jika ada.
void statistikBST(adrBST root) {
    cout << "Jumlah node = " << jumlahNode(root) << endl;
    if (root != Nil) {
        cout << "ID minimum  = " << minimumBST(root)->info.idFilm << endl;
        cout << "ID maksimum = " << maksimumBST(root)->info.idFilm << endl;
        int tinggi = tinggiBST(root);
        cout << "Tinggi BST  = " << tinggi << " sisi (" << tinggi + 1 << " tingkat)" << endl;
    } else {
        cout << "BST kosong." << endl;
    }
}
