#include "menu.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

Menu daftarMenu[MAX_MENU];
int jumlahMenu = 0;

void initMenuAwal() {
    daftarMenu[0] = {"K01", "Espresso", "Espresso Based", 18000};
    daftarMenu[1] = {"K02", "Caffe Latte", "Espresso Based", 25000};
    daftarMenu[2] = {"K03", "Caramel Macchiato", "Espresso Based", 28000};
    daftarMenu[3] = {"K04", "V60 Manual Brew", "Manual Brew", 24000};
    daftarMenu[4] = {"N01", "Matcha Latte", "Non-Coffee", 26000};
    daftarMenu[5] = {"S01", "Croissant", "Snack", 20000};
    jumlahMenu = 6;
}

void tampilkanMenu(Menu *ptrMenu, int n) {
    cout << "\n================ DAFTAR MENU KEDAI KOPI ================\n";
    if (n == 0) {
        cout << "Belum ada menu yang terdaftar.\n";
        return;
    }
    cout << left << setw(6) << "Kode"
         << setw(22) << "Nama Menu"
         << setw(18) << "Kategori"
         << "Harga\n";
    cout << "--------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << left << setw(6) << (ptrMenu + i)->kode
             << setw(22) << (ptrMenu + i)->nama
             << setw(18) << (ptrMenu + i)->kategori
             << "Rp " << (ptrMenu + i)->harga << "\n";
    }
    cout << "========================================================\n";
}

void tambahMenu(Menu *ptrMenu, int &n) {
    if (n >= MAX_MENU) {
        cout << "[!] Kapasitas menu penuh!\n";
        return;
    }
    Menu baru;
    cout << "\n--- Tambah Menu Baru ---\n";
    cout << "Kode Menu   : "; cin >> baru.kode;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nama Menu   : "; getline(cin, baru.nama);
    cout << "Kategori    : "; getline(cin, baru.kategori);
    cout << "Harga (Rp)  : "; cin >> baru.harga;

    *(ptrMenu + n) = baru;
    n++;
    cout << "[OK] Menu \"" << baru.nama << "\" berhasil ditambahkan!\n";
}

void hapusMenu(Menu *ptrMenu, int &n) {
    if (n == 0) {
        cout << "[!] Daftar menu kosong!\n";
        return;
    }
    string kodeCari;
    cout << "\nMasukkan Kode Menu yang akan dihapus: ";
    cin >> kodeCari;

    int idx = -1;
    for (int i = 0; i < n; i++) {
        if ((ptrMenu + i)->kode == kodeCari) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        cout << "[!] Menu dengan kode \"" << kodeCari << "\" tidak ditemukan.\n";
        return;
    }
    for (int i = idx; i < n - 1; i++) {
        *(ptrMenu + i) = *(ptrMenu + i + 1);
    }
    n--;
    cout << "[OK] Menu berhasil dihapus.\n";
}

Menu* cariMenuByKode(Menu *ptrMenu, int n, string kode) {
    for (int i = 0; i < n; i++) {
        if ((ptrMenu + i)->kode == kode) {
            return (ptrMenu + i);
        }
    }
    return nullptr;
}
