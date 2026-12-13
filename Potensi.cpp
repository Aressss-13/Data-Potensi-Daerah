
#include <iostream>
#include <sstream>
#include <string>
#include <cctype>
#include "Potensi.h"
#include "Daerah.h"

using namespace std;

int bacaIDPotensi() {
    string input;
    string sisa;
    int id;

    while (true) {
        cout << "ID Potensi: ";
        getline(cin >> ws, input);

        stringstream cek(input);

        if ((cek >> id) && !(cek >> sisa) && id > 0) {
            return id;
        }

        cout << "Input tidak valid! ID harus berupa angka positif.\n";
    }
}

string bacaTeksPotensi(const string &pesan) {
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

void createListPotensi(ListPotensi &L) {
    L.first = nullptr;
}

Potensi* cariPotensi(ListPotensi L, int id) {
    Potensi *p = L.first;

    while (p != nullptr) {
        if (p->id == id) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

void tambahPotensi(ListPotensi &L) {
    int id = bacaIDPotensi();

    if (cariPotensi(L, id) != nullptr) {
        cout << "ID sudah digunakan!\n";
        return;
    }

    string nama = bacaTeksPotensi("Nama Potensi: ");
    string kategori = bacaTeksPotensi("Kategori: ");

    Potensi *p = new Potensi;

    p->id = id;
    p->nama = nama;
    p->kategori = kategori;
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

    cout << "\n=== DAFTAR POTENSI DAERAH ===\n";

    while (p != nullptr) {
        cout << "ID: " << p->id << endl;
        cout << "Nama: " << p->nama << endl;
        cout << "Kategori: " << p->kategori << endl;
        cout << "--------------------------\n";

        p = p->next;
    }
}
