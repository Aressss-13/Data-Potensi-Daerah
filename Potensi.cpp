
#include <iostream>
#include <limits>
#include "Potensi.h"
#include "Daerah.h"

using namespace std;

void createListPotensi(ListPotensi &L) {
    L.first = nullptr;
}

Potensi* cariPotensi(ListPotensi L, int id) {
    Potensi *p = L.first;

    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }

    return nullptr;
}

void tambahPotensi(ListPotensi &L) {
    Potensi *p = new Potensi;

    cout << "ID Potensi: ";
    cin >> p->id;

    if (cariPotensi(L, p->id) != nullptr) {
        cout << "ID sudah digunakan!\n";
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nama Potensi: ";
    getline(cin, p->nama);

    cout << "Kategori: ";
    getline(cin, p->kategori);

    p->next = nullptr;

    if (L.first == nullptr) {
        L.first = p;
    } else {
        Potensi *q = L.first;

        while (q->next != nullptr) {
            q = q->next;
        }

        q->next = p;
    }

    cout << "Potensi berhasil ditambahkan!\n";
}

void tampilSemuaPotensi(ListPotensi L) {
    Potensi *p = L.first;

    if (p == nullptr) {
        cout << "Belum ada data potensi!\n";
        return;
    }

    while (p != nullptr) {
        cout << p->id << " - "
             << p->nama << " - "
             << p->kategori << endl;

        p = p->next;
    }
}

