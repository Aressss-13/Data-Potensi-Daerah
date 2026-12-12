
#ifndef DAERAH_H
#define DAERAH_H

#include <string>
#include "Relasi.h"
using namespace std;

struct Daerah {
    int id;
    string nama;
    string provinsi;
    double pendapatan;

    Daerah *next;
    Daerah *prev;
    Relasi *firstRelasi;
};

struct ListDaerah {
    Daerah *first;
};

void createListDaerah(ListDaerah &L);
Daerah* cariDaerah(ListDaerah L, int id);
void tambahDaerah(ListDaerah &L);
void hapusDaerah(ListDaerah &L);
void tampilSemuaDaerah(ListDaerah L);
void cariPotensiDariDaerah(ListDaerah L);
void tampilKayaMiskin(ListDaerah L);
void dealokasi(ListDaerah &Ld, ListPotensi &Lp);

#endif

