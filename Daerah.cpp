
#include <iostream>
#include <limits>
#include "Daerah.h"
#include "Potensi.h"

using namespace std;

void createListDaerah(ListDaerah &L) {
    L.first = nullptr;
}

Daerah* cariDaerah(ListDaerah L, int id) {
    Daerah *p = L.first;

    while (p != nullptr) {
        if (p->id == id) return p;
        p = p->next;
    }

    return nullptr;
}

void tambahDaerah(ListDaerah &L) {
    Daerah *p = new Daerah;

    cout << "ID Daerah: ";
    cin >> p->id;

    if (cariDaerah(L, p->id) != nullptr) {
        cout << "ID sudah digunakan!\n";
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nama Daerah: ";
    getline(cin, p->nama);

    cout << "Provinsi: ";
    getline(cin, p->provinsi);

    cout << "Pendapatan: ";
    cin >> p->pendapatan;

    p->firstRelasi = nullptr;
    p->prev = nullptr;
    p->next = L.first;

    if (L.first != nullptr) {
        L.first->prev = p;
    }

    L.first = p;

    cout << "Daerah berhasil ditambahkan!\n";
}

void hapusDaerah(ListDaerah &L) {
    int id;

    cout << "ID Daerah yang dihapus: ";
    cin >> id;

    Daerah *p = cariDaerah(L, id);

    if (p == nullptr) {
        cout << "Daerah tidak ditemukan!\n";
        return;
    }

    Relasi *r = p->firstRelasi;

    while (r != nullptr) {
        Relasi *hapus = r;
        r = r->next;
        delete hapus;
    }

    if (p->prev != nullptr) {
        p->prev->next = p->next;
    } else {
        L.first = p->next;
    }

    if (p->next != nullptr) {
        p->next->prev = p->prev;
    }

    delete p;
    cout << "Daerah berhasil dihapus!\n";
}

void tampilSemuaDaerah(ListDaerah L) {
    Daerah *d = L.first;

    if (d == nullptr) {
        cout << "Belum ada daerah!\n";
        return;
    }

    while (d != nullptr) {
        cout << "\nID: " << d->id
             << "\nNama: " << d->nama
             << "\nProvinsi: " << d->provinsi
             << "\nPendapatan: " << d->pendapatan
             << "\nPotensi: ";

        Relasi *r = d->firstRelasi;

        if (r == nullptr) cout << "Belum ada";

        while (r != nullptr) {
            cout << r->child->nama;

            if (r->next != nullptr) cout << ", ";

            r = r->next;
        }

        cout << endl;
        d = d->next;
    }
}

void cariPotensiDariDaerah(ListDaerah L) {
    int id;

    cout << "ID Daerah: ";
    cin >> id;

    Daerah *d = cariDaerah(L, id);

    if (d == nullptr) {
        cout << "Daerah tidak ditemukan!\n";
        return;
    }

    Relasi *r = d->firstRelasi;

    cout << "Potensi " << d->nama << ":\n";

    while (r != nullptr) {
        cout << "- " << r->child->nama << endl;
        r = r->next;
    }
}

void tampilKayaMiskin(ListDaerah L) {
    if (L.first == nullptr) {
        cout << "Belum ada daerah!\n";
        return;
    }

    Daerah *kaya = L.first;
    Daerah *miskin = L.first;
    Daerah *p = L.first->next;

    while (p != nullptr) {
        if (p->pendapatan > kaya->pendapatan)
            kaya = p;

        if (p->pendapatan < miskin->pendapatan)
            miskin = p;

        p = p->next;
    }

    cout << "Daerah terkaya: " << kaya->nama
         << " (" << kaya->pendapatan << ")\n";

    cout << "Daerah termiskin: " << miskin->nama
         << " (" << miskin->pendapatan << ")\n";
}

