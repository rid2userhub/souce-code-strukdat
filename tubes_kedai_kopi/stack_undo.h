#ifndef STACK_UNDO_H
#define STACK_UNDO_H

#include "data_types.h"


struct NodeStack {
    Pesanan data;
    NodeStack *next;
};

extern NodeStack *topStack;

bool isStackEmpty();
void pushUndo(Pesanan p);
bool popUndo(Pesanan &hasil);

#endif
