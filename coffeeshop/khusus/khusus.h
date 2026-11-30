#ifndef KHUSUS_H_INCLUDED
#define KHUSUS_H_INCLUDED

#include "../MLL-02/loyalty.h"
#include "../BST/transaksiBST.h"

// Transaksi pelanggan: cek member aktif, hitung poin sesuai level,
// update totalPoin di Loyalty, lalu simpan transaksi ke BST.
// return false kalau pelanggan bukan anggota coffee shop itu / nonaktif
bool prosesTransaksi(ListPelanggan LP, ListCoffeeShop LC, ListLoyalty &LL,
                     BST &T, infotypeTransaksi &data);

// Pelanggan dengan total poin tertinggi
int totalPoinPelanggan(ListLoyalty LL, adrPelanggan p);
adrPelanggan pelangganPoinTertinggi(ListPelanggan LP, ListLoyalty LL);

// Coffee shop dengan pendapatan transaksi terbesar
int pendapatanCoffeeShop(BST root, string idCoffeeShop);
adrCoffeeShop coffeeShopPendapatanTerbesar(ListCoffeeShop LC, BST root);

#endif // KHUSUS_H_INCLUDED
