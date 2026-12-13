
#include <iostream>
#include <sstream>
#include <string>
#include <cctype>
#include <cmath>
#include <iomanip>
#include "Daerah.h"
#include "Potensi.h"
#include "Relasi.h"

using namespace std;

int bacaID(const string &pesan) {
    string input, sisa;
    int nilai;

    while (true) {
        cout << pesan;
        getline(cin >> ws, input);

        stringstream cek(input);

        if ((cek >> nilai) && !(cek >> sisa) && nilai > 0) {
            return nilai;
        }

        cout << "Input tidak valid! Masukkan angka positif.\n";
    }
}

string bacaTeks(const string &pesan) {
    string teks;
    bool hanyaAngka;

    while (true) {
        cout << pesan;
        getline(cin >> ws, teks);

        hanyaAngka = !teks.empty();

        for (char c : teks) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                hanyaAngka = false;
                break;
            }
        }

        if (!teks.empty() && !hanyaAngka) {
            return teks;
        }

        cout << "Input tidak valid! Masukkan teks yang benar.\n";
    }
}

double bacaPendapatan() {
    string input, sisa;
    double nilai;

    while (true) {
        cout << "Pendapatan: ";
        getline(cin >> ws, input);

        stringstream cek(input);

        if ((cek >> nilai) && !(cek >> sisa) &&
            isfinite(nilai) && nilai >= 0) {
            return nilai;
        }

        cout << "Input tidak valid! Pendapatan harus berupa angka dan tidak boleh negatif.\n";
    }
}

void createListDaerah(ListDaerah &L) {
    L.first = nullptr;
}

Daerah* cariDaerah(ListDaerah L, int id) {
    Daerah *p = L.first;

    while (p != nullptr) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }

    return nullptr;
}

void tambahDaerah(ListDaerah &L) {
    int id = bacaID("ID Daerah: ");

    if (cariDaerah(L, id) != nullptr) {
        cout << "ID sudah digunakan!\n";
        return;
    }

    string nama = bacaTeks("Nama Daerah: ");
    string provinsi = bacaTeks("Provinsi: ");
    double pendapatan = bacaPendapatan();

    Daerah *p = new Daerah;

    p->id = id;
    p->nama = nama;
    p->provinsi = provinsi;
    p->pendapatan = pendapatan;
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
    int id = bacaID("ID Daerah yang dihapus: ");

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
string formatRupiah(double angka) {
    long long nilai = static_cast<long long>(angka);
    string hasil = to_string(nilai);

    for (int i = static_cast<int>(hasil.length()) - 3; i > 0; i -= 3) {
        hasil.insert(i, ".");
    }

    return "Rp" + hasil;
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
             << "\nPendapatan: " << formatRupiah(d->pendapatan)
             << "\nPotensi: ";

        Relasi *r = d->firstRelasi;

        if (r == nullptr) {
            cout << "Belum ada";
        }

        while (r != nullptr) {
            cout << r->child->nama;

            if (r->next != nullptr) {
                cout << ", ";
            }

            r = r->next;
        }

        cout << endl;
        d = d->next;
    }
}

void cariPotensiDariDaerah(ListDaerah L) {
    int id = bacaID("ID Daerah: ");

    Daerah *d = cariDaerah(L, id);

    if (d == nullptr) {
        cout << "Daerah tidak ditemukan!\n";
        return;
    }

    Relasi *r = d->firstRelasi;

    cout << "Potensi " << d->nama << ":\n";

    if (r == nullptr) {
        cout << "Belum ada potensi yang terhubung.\n";
        return;
    }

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
        if (p->pendapatan > kaya->pendapatan) {
            kaya = p;
        }

        if (p->pendapatan < miskin->pendapatan) {
            miskin = p;
        }

        p = p->next;
    }

    cout << "Daerah terkaya: " << kaya->nama
     << " (" << formatRupiah(kaya->pendapatan) << ")\n";

    cout << "Daerah termiskin: " << miskin->nama
     << " (" << formatRupiah(miskin->pendapatan) << ")\n";
}
