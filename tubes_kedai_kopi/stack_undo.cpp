#include "stack_undo.h"
#include <iostream>

using namespace std;

NodeStack *topStack = nullptr;

bool isStackEmpty() {
    return topStack == nullptr;
}

void pushUndo(Pesanan p) {
    NodeStack *baru = new NodeStack{p, topStack};
    topStack = baru;
}

bool popUndo(Pesanan &hasil) {
    if (isStackEmpty()) {
        cout << "[!] Stack Undo kosong! Tidak ada aksi yang bisa dibatalkan.\n";
        return false;
    }
    NodeStack *hapus = topStack;
    hasil = hapus->data;
    topStack = topStack->next;
    delete hapus;
    return true;
}
