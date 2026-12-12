
#include <iostream>
#include "Daerah.h"
#include "Potensi.h"
#include "Relasi.h"

using namespace std;

bool cekRelasi(Daerah *d, Potensi *p) {
    Relasi *r = d->firstRelasi;

    while (r != nullptr) {
        if (r->child == p) return true;
        r = r->next;
    }

    return false;
}

void tambahRelasi(ListDaerah Ld, ListPotensi Lp) {
    int idDaerah, idPotensi;

    cout << "ID Daerah: ";
    cin >> idDaerah;

    cout << "ID Potensi: ";
    cin >> idPotensi;

    Daerah *d = cariDaerah(Ld, idDaerah);
    Potensi *p = cariPotensi(Lp, idPotensi);

    if (d == nullptr || p == nullptr) {
        cout << "Data tidak ditemukan!\n";
        return;
    }

    if (cekRelasi(d, p)) {
        cout << "Relasi sudah ada!\n";
        return;
    }

    Relasi *r = new Relasi;
    r->child = p;
    r->next = d->firstRelasi;
    d->firstRelasi = r;

    cout << "Relasi berhasil dibuat!\n";
}

void cariDaerahDariPotensi(ListDaerah Ld, ListPotensi Lp) {
    int id;

    cout << "ID Potensi: ";
    cin >> id;

    Potensi *p = cariPotensi(Lp, id);

    if (p == nullptr) {
        cout << "Potensi tidak ditemukan!\n";
        return;
    }

    bool ditemukan = false;
    Daerah *d = Ld.first;

    while (d != nullptr) {
        if (cekRelasi(d, p)) {
            cout << "- " << d->nama << endl;
            ditemukan = true;
        }

        d = d->next;
    }

    if (!ditemukan) {
        cout << "Belum ada daerah yang memiliki potensi tersebut.\n";
    }
}

void hapusPotensi(ListDaerah Ld, ListPotensi &Lp) {
    int id;

    cout << "ID Potensi yang dihapus: ";
    cin >> id;

    Potensi *p = cariPotensi(Lp, id);

    if (p == nullptr) {
        cout << "Potensi tidak ditemukan!\n";
        return;
    }

    Daerah *d = Ld.first;

    while (d != nullptr) {
        Relasi *r = d->firstRelasi;
        Relasi *prev = nullptr;

        while (r != nullptr) {
            if (r->child == p) {
                if (prev == nullptr)
                    d->firstRelasi = r->next;
                else
                    prev->next = r->next;

                delete r;
                break;
            }

            prev = r;
            r = r->next;
        }

        d = d->next;
    }

    Potensi *q = Lp.first;
    Potensi *prev = nullptr;

    while (q != nullptr && q != p) {
        prev = q;
        q = q->next;
    }

    if (prev == nullptr)
        Lp.first = p->next;
    else
        prev->next = p->next;

    delete p;
    cout << "Potensi berhasil dihapus!\n";
}

