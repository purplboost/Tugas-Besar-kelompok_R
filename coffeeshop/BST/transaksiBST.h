#ifndef TRANSAKSIBST_H_INCLUDED
#define TRANSAKSIBST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define MAX_MENU 10

// key BST = tanggal transaksi (format YYYY-MM-DD)
struct infotypeTransaksi {
    string idPelanggan;
    string idCoffeeShop;
    string tanggal;
    string daftarMenu[MAX_MENU];
    int jumlahMenu;
    int totalBayar;
    int poinDiperoleh;
    string promoDigunakan;      // "-" kalau tidak pakai promo
};

typedef struct nodeTransaksi *adrTransaksi;

struct nodeTransaksi {
    infotypeTransaksi info;
    adrTransaksi left;
    adrTransaksi right;
};

typedef adrTransaksi BST;

// Primitif BST Transaksi (NIM 103012400084)
void createBST(BST &root);
adrTransaksi alokasiTransaksi(infotypeTransaksi data);
void dealokasiTransaksi(adrTransaksi &P);
void insertTransaksi(BST &root, adrTransaksi P);    // tanggal kembar masuk ke kanan
adrTransaksi findTransaksi(BST root, string tanggal);
adrTransaksi minTransaksi(BST root);
adrTransaksi maxTransaksi(BST root);
void deleteTransaksi(BST &root, string tanggal);
void showInfoTransaksi(adrTransaksi P);
void inOrder(BST root);
void preOrder(BST root);
void postOrder(BST root);
int countTransaksi(BST root);
int heightBST(BST root);

#endif // TRANSAKSIBST_H_INCLUDED
