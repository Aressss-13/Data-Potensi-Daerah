
#ifndef DAERAH_H
#define DAERAH_H

#include <string>
#include "Potensi.h"
#include "Relasi.h"

struct Daerah {
    int id;
    std::string nama;
    std::string provinsi;
    double pendapatan;

    Daerah *next;
    Daerah *prev;
    Relasi *firstRelasi;
};

struct ListDaerah {
    Daerah *first;
};

// Deklarasi fungsi daerah
void createListDaerah(ListDaerah &L);
Daerah* cariDaerah(ListDaerah L, int id);
void tambahDaerah(ListDaerah &L);
void hapusDaerah(ListDaerah &L);
void tampilSemuaDaerah(ListDaerah L);
void cariPotensiDariDaerah(ListDaerah L);
void tampilKayaMiskin(ListDaerah L);

// Dealokasi seluruh memori
void dealokasi(ListDaerah &Ld, ListPotensi &Lp);

#endif
