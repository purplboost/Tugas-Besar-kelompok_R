#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED

#include <cstdlib>
#include "MLL-02/loyalty.h"
#include "BST/transaksiBST.h"
#include "khusus/khusus.h"

string bacaBaris(string label);
int bacaAngka(string label);

void menuUtama(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL, BST &T);
void menuPelanggan(ListPelanggan &LP, ListLoyalty &LL);
void menuCoffeeShop(ListCoffeeShop &LC, ListLoyalty &LL);
void menuLoyalty(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL);
void menuTransaksi(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL, BST &T);

#endif // INTERFACE_H_INCLUDED
