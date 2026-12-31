#ifndef MENU_H
#define MENU_H

#include "data_types.h"
#include <string>
 
const int MAX_MENU = 20;
extern Menu daftarMenu[MAX_MENU];
extern int jumlahMenu;

void initMenuAwal();
void tampilkanMenu(Menu *ptrMenu, int n);
void tambahMenu(Menu *ptrMenu, int &n);
void hapusMenu(Menu *ptrMenu, int &n);
Menu* cariMenuByKode(Menu *ptrMenu, int n, string kode);

#endif
