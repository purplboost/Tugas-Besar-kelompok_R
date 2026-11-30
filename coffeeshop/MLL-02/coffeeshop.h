#ifndef COFFEESHOP_H_INCLUDED
#define COFFEESHOP_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypeCoffeeShop {
    string idCoffeeShop;
    string nama;
    string alamat;
    string kategori;
};

typedef struct elmCoffeeShop *adrCoffeeShop;

struct elmCoffeeShop {
    infotypeCoffeeShop info;
    adrCoffeeShop next;
    adrCoffeeShop prev;
};

struct ListCoffeeShop {
    adrCoffeeShop first;
    adrCoffeeShop last;
};

// Primitif DLL CoffeeShop (NIM 103012400084)
void createListCoffeeShop(ListCoffeeShop &L);
bool isEmptyCoffeeShop(ListCoffeeShop L);
adrCoffeeShop alokasiCoffeeShop(infotypeCoffeeShop data);
void dealokasiCoffeeShop(adrCoffeeShop &P);
void insertFirstCoffeeShop(ListCoffeeShop &L, adrCoffeeShop P);
void insertLastCoffeeShop(ListCoffeeShop &L, adrCoffeeShop P);
void insertAfterCoffeeShop(ListCoffeeShop &L, adrCoffeeShop Prec, adrCoffeeShop P);
void deleteFirstCoffeeShop(ListCoffeeShop &L, adrCoffeeShop &P);
void deleteLastCoffeeShop(ListCoffeeShop &L, adrCoffeeShop &P);
void deleteAfterCoffeeShop(ListCoffeeShop &L, adrCoffeeShop Prec, adrCoffeeShop &P);
adrCoffeeShop findCoffeeShopByID(ListCoffeeShop L, string idCoffeeShop);
void showAllCoffeeShop(ListCoffeeShop L);

#endif // COFFEESHOP_H_INCLUDED
