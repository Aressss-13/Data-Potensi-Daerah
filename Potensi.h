
#ifndef POTENSI_H
#define POTENSI_H

#include <string>
using namespace std;

struct Potensi {
    int id;
    string nama;
    string kategori;
    Potensi *next;
};

struct ListPotensi {
    Potensi *first;
};

void createListPotensi(ListPotensi &L);
Potensi* cariPotensi(ListPotensi L, int id);
void tambahPotensi(ListPotensi &L);
void hapusPotensi(struct ListDaerah Ld, ListPotensi &Lp);
void tampilSemuaPotensi(ListPotensi L);

#endif

