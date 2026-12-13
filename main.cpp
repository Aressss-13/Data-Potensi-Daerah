#include <iostream>
#include <sstream>
#include <string>
#include "Daerah.h"
#include "Potensi.h"
#include "Relasi.h"

using namespace std;

void tambahRelasi(ListDaerah Ld, ListPotensi Lp);
void cariDaerahDariPotensi(ListDaerah Ld, ListPotensi Lp);
void hapusPotensi(ListDaerah Ld, ListPotensi &Lp);

int main() {
    ListDaerah LD;
    ListPotensi LP;

    createListDaerah(LD);
    createListPotensi(LP);

    int pilihan;
    string input;
    string sisa;

    do {
        cout << "\n===== DATA POTENSI DAERAH =====\n";
        cout << "1. Tambah Daerah\n";
        cout << "2. Tambah Potensi\n";
        cout << "3. Hubungkan Daerah dan Potensi\n";
        cout << "4. Hapus Daerah\n";
        cout << "5. Hapus Potensi\n";
        cout << "6. Tampilkan Semua Daerah dan Potensi\n";
        cout << "7. Cari Daerah Berdasarkan Potensi\n";
        cout << "8. Cari Potensi Berdasarkan Daerah\n";
        cout << "9. Daerah Terkaya dan Termiskin\n";
        cout << "10. Tampilkan Semua Potensi\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";

        getline(cin >> ws, input);

        stringstream cek(input);

        if (!(cek >> pilihan) || (cek >> sisa) ||
            pilihan < 0 || pilihan > 10) {
            cout << "Input tidak valid! Masukkan angka 0 sampai 10.\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                tambahDaerah(LD);
                break;

            case 2:
                tambahPotensi(LP);
                break;

            case 3:
                tambahRelasi(LD, LP);
                break;

            case 4:
                hapusDaerah(LD);
                break;

            case 5:
                hapusPotensi(LD, LP);
                break;

            case 6:
                tampilSemuaDaerah(LD);
                break;

            case 7:
                cariDaerahDariPotensi(LD, LP);
                break;

            case 8:
                cariPotensiDariDaerah(LD);
                break;

            case 9:
                tampilKayaMiskin(LD);
                break;

            case 10:
                tampilSemuaPotensi(LP);
                break;

            case 0:
                cout << "Program selesai.\n";
                break;
        }

    } while (pilihan != 0);

    return 0;
}
