#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <string>

using namespace std;

struct Menu {
    string kode;
    string nama;
    string kategori;
    int harga;
};

struct Pesanan {
    int noAntrean;
    string namaPemesan;
    string itemPesanan;
    int totalHarga;
};

#endif
