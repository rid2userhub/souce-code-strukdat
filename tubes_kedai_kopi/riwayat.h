#ifndef RIWAYAT_H
#define RIWAYAT_H

#include "data_types.h"


struct NodeSLL {
    Pesanan data;
    NodeSLL *next;
};

extern NodeSLL *headRiwayat;

void tambahRiwayat(Pesanan p);
void tampilkanRiwayat();
void cariRiwayat();
void tampilkanStatistika();

#endif
