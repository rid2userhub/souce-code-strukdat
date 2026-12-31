#include "queue.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

NodeQueue *frontQ = nullptr;
NodeQueue *rearQ  = nullptr;
int counterAntrean = 1;

bool isQueueEmpty() {
    return frontQ == nullptr;
}


void enqueue(Pesanan p) {
    NodeQueue *baru = new NodeQueue{p, nullptr};
    if (isQueueEmpty()) {
        frontQ = rearQ = baru;
    } else {
        rearQ->next = baru;
        rearQ = baru;
    }
}

bool dequeue(Pesanan &hasil) {
    if (isQueueEmpty()) {
        cout << "[!] Antrean kosong (underflow)! Tidak ada pesanan untuk diproses.\n";
        return false;
    }
    NodeQueue *hapus = frontQ;
    hasil = hapus->data;
    frontQ = frontQ->next;
    if (frontQ == nullptr) {
        rearQ = nullptr;
    }
    delete hapus;
    return true;
}

void tampilkanAntrean() {
    cout << "\n================ ANTREAN PESANAN (FIFO) ================\n";
    if (isQueueEmpty()) {
        cout << "Saat ini tidak ada pesanan dalam antrean.\n";
        return;
    }
    cout << left << setw(6) << "No."
         << setw(16) << "Pemesan"
         << setw(24) << "Item Pesanan"
         << "Total Harga\n";
    cout << "--------------------------------------------------------\n";
    NodeQueue *curr = frontQ;
    while (curr != nullptr) {
        cout << left << setw(6) << curr->data.noAntrean
             << setw(16) << curr->data.namaPemesan
             << setw(24) << curr->data.itemPesanan
             << "Rp " << curr->data.totalHarga << "\n";
        curr = curr->next;
    }
    cout << "========================================================\n";
}

void cariAntrean() {
    if (isQueueEmpty()) {
        cout << "[!] Antrean kosong.\n";
        return;
    }
    string keyword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nMasukkan Nama Pemesan yang dicari: ";
    getline(cin, keyword);

    NodeQueue *curr = frontQ;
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
        cout << "[!] Pesanan atas nama \"" << keyword << "\" tidak ditemukan di antrean.\n";
    }
}
