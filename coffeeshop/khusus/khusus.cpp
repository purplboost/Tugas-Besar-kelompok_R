#include "khusus.h"

bool prosesTransaksi(ListPelanggan LP, ListCoffeeShop LC, ListLoyalty &LL,
                     BST &T, infotypeTransaksi &data) {
    adrPelanggan p = findPelangganByID(LP, data.idPelanggan);
    adrCoffeeShop c = findCoffeeShopByID(LC, data.idCoffeeShop);
    if (p == nullptr || c == nullptr) {
        return false;
    }

    adrLoyalty r = findLoyalty(LL, p, c);
    if (r == nullptr) {
        return false;
    }
    if (r->info.statusKeanggotaan != "Aktif") {
        return false;
    }

    data.poinDiperoleh = hitungPoin(r->info.levelMember, data.totalBayar);
    tambahPoin(r, data.poinDiperoleh);
    insertTransaksi(T, alokasiTransaksi(data));
    return true;
}
