#ifndef FILM_AKTOR_H
#define FILM_AKTOR_H

#include <iostream>
#include <string>

using namespace std;

#define Nil NULL

// ===== MLL =====

struct InfoFilm {
    int idFilm;
    string judul;
    int tahunRilis;
    int jumlahPenonton;
};

struct InfoAktor {
    int idAktor;
    string nama;
    int usia;
    string negara;
};

typedef struct ElmAktor *adrAktor;
typedef struct ElmRelasi *adrRelasi;
typedef struct ElmFilm *adrFilm;

struct ElmAktor {
    InfoAktor info;
    adrAktor next;
};

struct ElmRelasi {
    adrAktor child;
    string namaKarakter;
    string statusPeran;
    adrRelasi next;
};

struct ElmFilm {
    InfoFilm info;
    adrRelasi firstRelasi;
    adrFilm next;
};

struct ListParent {
    adrFilm first;
};

struct ListChild {
    adrAktor first;
};

// Spesifikasi I.S. dan F.S. ada di atas setiap definisi di film_aktor.cpp.
void createList(ListParent &LP, ListChild &LC);
adrFilm cariFilm(ListParent LP, int id);
adrAktor cariAktor(ListChild LC, int id);
adrRelasi cariRelasi(adrFilm film, int idAktor);
adrFilm alokasiFilm(InfoFilm data);
adrAktor alokasiAktor(InfoAktor data);
adrRelasi alokasiRelasi(adrAktor aktor, string karakter, string peran);
void insertFirstFilm(ListParent &LP, adrFilm p);
void insertLastAktor(ListChild &LC, adrAktor q);
void insertLastRelasi(adrFilm film, adrRelasi r);
bool hapusRelasi(adrFilm film, int idAktor);
bool hapusAktor(ListParent LP, ListChild &LC, int id);
void hapusFilmMLL(ListParent &LP, int id);
int jumlahAktor(adrFilm film);
int jumlahFilm(ListParent LP, int idAktor);
void bersihkanMLL(ListParent &LP, ListChild &LC);

// ===== BST =====

typedef struct NodeBST *adrBST;

struct NodeBST {
    InfoFilm info;
    adrBST left;
    adrBST right;
};

adrBST alokasiBST(InfoFilm data);
void insertBST(adrBST &root, InfoFilm data);
adrBST cariBST(adrBST root, int id);
adrBST minimumBST(adrBST root);
adrBST maksimumBST(adrBST root);
void hapusBST(adrBST &root, int id);
void inOrder(adrBST root);
void preOrder(adrBST root);
void postOrder(adrBST root);
int tinggiBST(adrBST root);
int jumlahNode(adrBST root);
void bersihkanBST(adrBST &root);

// ===== FITUR =====

bool hapusFilm(ListParent &LP, adrBST &root, int id);
void cetakFilm(InfoFilm data);
void cetakAktor(InfoAktor data);
void cetakPeran(adrRelasi r);
void tampilPemeran(adrFilm film);
bool lebihAwal(adrFilm a, adrFilm b);
adrFilm filmBerikutnya(ListParent LP, int idAktor, adrFilm terakhir);
void tampilFilmografi(ListParent LP, adrAktor aktor);
void semuaFilm(ListParent LP);
void semuaAktor(ListParent LP, ListChild LC);
int jumlahBersama(ListParent LP, int idA, int idB);
void pasanganTeratas(ListParent LP, ListChild LC);
void filmSejuta(ListParent LP);
void tampilTraversal(adrBST root);
void statistikBST(adrBST root);

#endif
