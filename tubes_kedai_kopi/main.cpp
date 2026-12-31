#include <iostream>
#include <string>
#include <limits>

#include "data_types.h"
#include "menu.h"
#include "queue.h"
#include "riwayat.h"
#include "stack_undo.h"

using namespace std;

int main() {
    initMenuAwal();
    int pilihan;

    do {
        cout << "\n========================================================\n";
        cout << "   SISTEM MANAJEMEN PESANAN & ANTREAN KEDAI KOPI\n";
        cout << "                    (KELOMPOK 2)\n";
        cout << "========================================================\n";
        cout << "1. Manajemen Menu Kopi (Array & Pointer)\n";
        cout << "2. Antrean Pesanan (Queue - FIFO)\n";
        cout << "3. Riwayat & Statistika (Single Linked List)\n";
        cout << "4. Undo Pesanan Terakhir Dibatalkan (Stack - LIFO)\n";
        cout << "0. Keluar\n";
        cout << "--------------------------------------------------------\n";
        cout << "Pilih menu [0-4]: ";
        cin >> pilihan;

        if (pilihan == 1) {
            int sub;
            cout << "\n--- Sub-Menu Kopi ---\n";
            cout << "1. Tampilkan Menu\n2. Tambah Menu\n3. Hapus Menu\nPilih: ";
            cin >> sub;
            if (sub == 1) tampilkanMenu(daftarMenu, jumlahMenu);
            else if (sub == 2) tambahMenu(daftarMenu, jumlahMenu);
            else if (sub == 3) hapusMenu(daftarMenu, jumlahMenu);
            else cout << "[!] Pilihan tidak valid.\n";

        } else if (pilihan == 2) {
            int sub;
            cout << "\n--- Sub-Menu Antrean ---\n";
            cout << "1. Tambah Pesanan (Enqueue)\n"
                 << "2. Tampilkan Antrean\n"
                 << "3. Cari Pesanan di Antrean\n"
                 << "4. Proses Pesanan Terdepan (Dequeue -> SLL)\n"
                 << "5. Batalkan Pesanan Terdepan (Dequeue -> Stack Undo)\n"
                 << "Pilih: ";
            cin >> sub;

            if (sub == 1) {
                tampilkanMenu(daftarMenu, jumlahMenu);
                Pesanan p;
                string kode;
                int qty;
                p.noAntrean = counterAntrean++;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Nama Pemesan : "; getline(cin, p.namaPemesan);
                cout << "Kode Menu    : "; cin >> kode;
                Menu *m = cariMenuByKode(daftarMenu, jumlahMenu, kode);
                if (m == nullptr) {
                    cout << "[!] Kode menu tidak ditemukan. Pesanan dibatalkan.\n";
                    counterAntrean--;
                } else {
                    cout << "Jumlah       : "; cin >> qty;
                    p.itemPesanan = to_string(qty) + "x " + m->nama;
                    p.totalHarga = m->harga * qty;
                    enqueue(p);
                    cout << "[OK] Pesanan No." << p.noAntrean << " atas nama "
                         << p.namaPemesan << " masuk ke antrean.\n";
                }
            } else if (sub == 2) {
                tampilkanAntrean();
            } else if (sub == 3) {
                cariAntrean();
            } else if (sub == 4) {
                Pesanan selesai;
                if (dequeue(selesai)) {
                    tambahRiwayat(selesai);
                    cout << "[OK] Pesanan No." << selesai.noAntrean
                         << " (" << selesai.namaPemesan << ") selesai & dipindah ke Riwayat (SLL).\n";
                }
            } else if (sub == 5) {
                Pesanan batal;
                if (dequeue(batal)) {
                    pushUndo(batal);
                    cout << "[OK] Pesanan No." << batal.noAntrean
                         << " (" << batal.namaPemesan << ") dibatalkan & disimpan ke Stack Undo.\n";
                }
            } else {
                cout << "[!] Pilihan tidak valid.\n";
            }

        } else if (pilihan == 3) {
            int sub;
            cout << "\n--- Sub-Menu Riwayat & Statistika ---\n";
            cout << "1. Tampilkan Riwayat\n2. Cari Riwayat\n3. Tampilkan Statistika\nPilih: ";
            cin >> sub;
            if (sub == 1) tampilkanRiwayat();
            else if (sub == 2) cariRiwayat();
            else if (sub == 3) tampilkanStatistika();
            else cout << "[!] Pilihan tidak valid.\n";

        } else if (pilihan == 4) {
            Pesanan kembali;
            if (popUndo(kembali)) {
                enqueue(kembali);
                cout << "[OK] Undo berhasil! Pesanan No." << kembali.noAntrean
                     << " (" << kembali.namaPemesan << ") dikembalikan ke antrean.\n";
            }

        } else if (pilihan == 0) {
            cout << "\nTerima kasih telah menggunakan sistem ini. Program selesai.\n";
        } else {
            cout << "[!] Pilihan menu tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}
