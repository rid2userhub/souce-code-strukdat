#include "riwayat.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

NodeSLL *headRiwayat = nullptr;

void tambahRiwayat(Pesanan p) {
    NodeSLL *baru = new NodeSLL{p, nullptr};
    if (headRiwayat == nullptr) {
        headRiwayat = baru;
    } else {
        NodeSLL *curr = headRiwayat;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = baru;
    }
}

void tampilkanRiwayat() {
    cout << "\n============= RIWAYAT PESANAN SELESAI (SLL) ============\n";
    if (headRiwayat == nullptr) {
        cout << "Belum ada transaksi yang selesai diproses.\n";
        return;
    }
    cout << left << setw(6) << "No."
         << setw(16) << "Pemesan"
         << setw(24) << "Item Pesanan"
         << "Total Harga\n";
    cout << "--------------------------------------------------------\n";
    NodeSLL *curr = headRiwayat;
    while (curr != nullptr) {
        cout << left << setw(6) << curr->data.noAntrean
             << setw(16) << curr->data.namaPemesan
             << setw(24) << curr->data.itemPesanan
             << "Rp " << curr->data.totalHarga << "\n";
        curr = curr->next;
    }
    cout << "========================================================\n";
}

void cariRiwayat() {
    if (headRiwayat == nullptr) {
        cout << "[!] Riwayat transaksi masih kosong.\n";
        return;
    }
    string keyword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nMasukkan Nama Pemesan di riwayat: ";
    getline(cin, keyword);

    NodeSLL *curr = headRiwayat;
    bool ketemu = false;
    while (curr != nullptr) {
        if (curr->data.namaPemesan == keyword) {
            cout << "[Ditemukan] No." << curr->data.noAntrean
                 << " | " << curr->data.namaPemesan
                 << " | " << curr->data.itemPesanan
                 << " | Rp " << curr->data.totalHarga << "\n";
            ketemu = true;
        }
        curr = curr->next;
    }
    if (!ketemu) {
        cout << "[!] Riwayat atas nama \"" << keyword << "\" tidak ditemukan.\n";
    }
}


void tampilkanStatistika() {
    cout << "\n================== STATISTIKA PENJUALAN ================\n";
    if (headRiwayat == nullptr) {
        cout << "[!] Belum ada data transaksi selesai untuk dihitung.\n";
        return;
    }
    int totalTransaksi = 0;
    int totalOmzet = 0;
    int minVal = headRiwayat->data.totalHarga;
    int maxVal = headRiwayat->data.totalHarga;
    string pemesanMin = headRiwayat->data.namaPemesan;
    string pemesanMax = headRiwayat->data.namaPemesan;

    NodeSLL *curr = headRiwayat;
    while (curr != nullptr) {
        int harga = curr->data.totalHarga;
        totalTransaksi++;
        totalOmzet += harga;
        if (harga < minVal) {
            minVal = harga;
            pemesanMin = curr->data.namaPemesan;
        }
        if (harga > maxVal) {
            maxVal = harga;
            pemesanMax = curr->data.namaPemesan;
        }
        curr = curr->next;
    }
    double rataRata = static_cast<double>(totalOmzet) / totalTransaksi;

    cout << "Total Pesanan Selesai : " << totalTransaksi << " transaksi\n";
    cout << "Total Omzet           : Rp " << totalOmzet << "\n";
    cout << "Rata-rata Transaksi   : Rp " << fixed << setprecision(0) << rataRata << "\n";
    cout << "Transaksi Tertinggi   : Rp " << maxVal << " (" << pemesanMax << ")\n";
    cout << "Transaksi Terendah    : Rp " << minVal << " (" << pemesanMin << ")\n";
    cout << "========================================================\n";
}
