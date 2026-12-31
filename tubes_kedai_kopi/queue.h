#ifndef QUEUE_H
#define QUEUE_H

#include "data_types.h"

struct NodeQueue {
    Pesanan data;
    NodeQueue *next;
};

extern NodeQueue *frontQ;
extern NodeQueue *rearQ;
extern int counterAntrean;

bool isQueueEmpty();
void enqueue(Pesanan p);
bool dequeue(Pesanan &hasil);
void tampilkanAntrean();
void cariAntrean();

#endif
