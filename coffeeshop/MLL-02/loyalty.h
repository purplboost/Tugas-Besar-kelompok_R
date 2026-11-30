#ifndef LOYALTY_H_INCLUDED
#define LOYALTY_H_INCLUDED

#include "pelanggan.h"
#include "coffeeshop.h"

struct infotypeLoyalty {
    string noMember;
    string tanggalBergabung;    // format YYYY-MM-DD
    string levelMember;         // Bronze / Silver / Gold
    int totalPoin;
    string statusKeanggotaan;   // Aktif / Nonaktif
};

typedef struct elmLoyalty *adrLoyalty;

struct elmLoyalty {
    infotypeLoyalty info;
    adrPelanggan pelanggan;     // penunjuk ke Parent
    adrCoffeeShop coffeeShop;   // penunjuk ke Child
    adrLoyalty next;
    adrLoyalty prev;
};

struct ListLoyalty {
    adrLoyalty first;
    adrLoyalty last;
};

// Primitif DLL Loyalty (NIM 103012400084)
void createListLoyalty(ListLoyalty &L);
bool isEmptyLoyalty(ListLoyalty L);
adrLoyalty alokasiLoyalty(infotypeLoyalty data, adrPelanggan p, adrCoffeeShop c);
void dealokasiLoyalty(adrLoyalty &R);
void insertLastLoyalty(ListLoyalty &L, adrLoyalty R);
void insertAfterLoyalty(ListLoyalty &L, adrLoyalty Prec, adrLoyalty R);
void deleteFirstLoyalty(ListLoyalty &L, adrLoyalty &R);
void deleteLastLoyalty(ListLoyalty &L, adrLoyalty &R);
void deleteAfterLoyalty(ListLoyalty &L, adrLoyalty Prec, adrLoyalty &R);
adrLoyalty findLoyalty(ListLoyalty L, adrPelanggan p, adrCoffeeShop c);
adrLoyalty findLoyaltyByMember(ListLoyalty L, string noMember);

// Operasi MLL
bool connectLoyalty(ListLoyalty &L, adrPelanggan p, adrCoffeeShop c, infotypeLoyalty data);
bool disconnectLoyalty(ListLoyalty &L, adrPelanggan p, adrCoffeeShop c);
void deletePelangganByID(ListPelanggan &LP, ListLoyalty &LL, string idPelanggan);
void deleteCoffeeShopByID(ListCoffeeShop &LC, ListLoyalty &LL, string idCoffeeShop);

void showCoffeeShopByPelanggan(ListLoyalty LL, adrPelanggan p);
void showPelangganByCoffeeShop(ListLoyalty LL, adrCoffeeShop c);
void showAllMLL(ListPelanggan LP, ListLoyalty LL);
int countCoffeeShopByPelanggan(ListLoyalty LL, adrPelanggan p);
int countPelangganByCoffeeShop(ListLoyalty LL, adrCoffeeShop c);

// Poin per level: Bronze x1, Silver x2, Gold x3 untuk tiap kelipatan Rp10.000
int hitungPoin(string levelMember, int totalBayar);
void tambahPoin(adrLoyalty R, int poin);

#endif // LOYALTY_H_INCLUDED
