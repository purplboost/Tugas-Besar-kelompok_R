#ifndef PELANGGAN_H_INCLUDED
#define PELANGGAN_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypePelanggan {
    string idPelanggan;
    string nama;
    string noTelepon;
};

typedef struct elmPelanggan *adrPelanggan;

struct elmPelanggan {
    infotypePelanggan info;
    adrPelanggan next;
};

struct ListPelanggan {
    adrPelanggan first;
};

// Primitif SLL Pelanggan (NIM 103012400084)
void createListPelanggan(ListPelanggan &L);
bool isEmptyPelanggan(ListPelanggan L);
adrPelanggan alokasiPelanggan(infotypePelanggan data);
void dealokasiPelanggan(adrPelanggan &P);
void insertFirstPelanggan(ListPelanggan &L, adrPelanggan P);
void insertLastPelanggan(ListPelanggan &L, adrPelanggan P);
void insertAfterPelanggan(ListPelanggan &L, adrPelanggan Prec, adrPelanggan P);
void deleteFirstPelanggan(ListPelanggan &L, adrPelanggan &P);
void deleteLastPelanggan(ListPelanggan &L, adrPelanggan &P);
void deleteAfterPelanggan(ListPelanggan &L, adrPelanggan Prec, adrPelanggan &P);
adrPelanggan findPelangganByID(ListPelanggan L, string idPelanggan);
void showAllPelanggan(ListPelanggan L);

#endif // PELANGGAN_H_INCLUDED
