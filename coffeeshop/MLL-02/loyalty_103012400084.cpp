#include "loyalty.h"

void createListLoyalty(ListLoyalty &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyLoyalty(ListLoyalty L) {
    return (L.first == nullptr);
}

adrLoyalty alokasiLoyalty(infotypeLoyalty data, adrPelanggan p, adrCoffeeShop c) {
    adrLoyalty r = new elmLoyalty;
    r->info = data;
    r->pelanggan = p;
    r->coffeeShop = c;
    r->next = nullptr;
    r->prev = nullptr;
    return r;
}

void dealokasiLoyalty(adrLoyalty &R) {
    delete R;
    R = nullptr;
}


void insertLastLoyalty(ListLoyalty &L, adrLoyalty R) {
    if (isEmptyLoyalty(L)) {
        L.first = R;
        L.last = R;
    } else {
        R->prev = L.last;
        L.last->next = R;
        L.last = R;
    }
}

void insertAfterLoyalty(ListLoyalty &L, adrLoyalty Prec, adrLoyalty R) {
    if (Prec == L.last) {
        insertLastLoyalty(L, R);
    } else {
        R->next = Prec->next;
        R->prev = Prec;
        Prec->next->prev = R;
        Prec->next = R;
    }
}


void deleteFirstLoyalty(ListLoyalty &L, adrLoyalty &R) {
    if (isEmptyLoyalty(L)) {
        R = nullptr;
    } else if (L.first == L.last) {
        R = L.first;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        R = L.first;
        L.first = R->next;
        L.first->prev = nullptr;
        R->next = nullptr;
    }
}

void deleteLastLoyalty(ListLoyalty &L, adrLoyalty &R) {
    if (isEmptyLoyalty(L)) {
        R = nullptr;
    } else if (L.first == L.last) {
        R = L.last;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        R = L.last;
        L.last = R->prev;
        L.last->next = nullptr;
        R->prev = nullptr;
    }
}

void deleteAfterLoyalty(ListLoyalty &L, adrLoyalty Prec, adrLoyalty &R) {
    R = Prec->next;
    if (R == nullptr) {
        return;
    }
    if (R == L.last) {
        deleteLastLoyalty(L, R);
    } else {
        Prec->next = R->next;
        R->next->prev = Prec;
        R->next = nullptr;
        R->prev = nullptr;
    }
}


adrLoyalty findLoyalty(ListLoyalty L, adrPelanggan p, adrCoffeeShop c) {
    adrLoyalty r = L.first;
    while (r != nullptr) {
        if (r->pelanggan == p && r->coffeeShop == c) {
            return r;
        }
        r = r->next;
    }
    return nullptr;
}

adrLoyalty findLoyaltyByMember(ListLoyalty L, string noMember) {
    adrLoyalty r = L.first;
    while (r != nullptr) {
        if (r->info.noMember == noMember) {
            return r;
        }
        r = r->next;
    }
    return nullptr;
}


bool connectLoyalty(ListLoyalty &L, adrPelanggan p, adrCoffeeShop c, infotypeLoyalty data) {
    if (p == nullptr || c == nullptr) {
        return false;
    }
    if (findLoyalty(L, p, c) != nullptr) {
        return false;
    }
    adrLoyalty r = alokasiLoyalty(data, p, c);
    insertLastLoyalty(L, r);
    return true;
}


// lepas 1 elemen dari list, di posisi mana aja
void lepasLoyalty(ListLoyalty &L, adrLoyalty R) {
    adrLoyalty hapus;
    if (R == L.first) {
        deleteFirstLoyalty(L, hapus);
    } else if (R == L.last) {
        deleteLastLoyalty(L, hapus);
    } else {
        R->prev->next = R->next;
        R->next->prev = R->prev;
        R->next = nullptr;
        R->prev = nullptr;
    }
}

bool disconnectLoyalty(ListLoyalty &L, adrPelanggan p, adrCoffeeShop c) {
    adrLoyalty r = findLoyalty(L, p, c);
    if (r == nullptr) {
        return false;
    }
    lepasLoyalty(L, r);
    dealokasiLoyalty(r);
    return true;
}


void deletePelangganByID(ListPelanggan &LP, ListLoyalty &LL, string idPelanggan) {
    adrPelanggan p = findPelangganByID(LP, idPelanggan);
    if (p == nullptr) {
        cout << "pelanggan tidak ditemukan" << endl;
        return;
    }

    adrLoyalty r = LL.first;
    while (r != nullptr) {
        adrLoyalty berikut = r->next;
        if (r->pelanggan == p) {
            lepasLoyalty(LL, r);
            dealokasiLoyalty(r);
        }
        r = berikut;
    }

    adrPelanggan hapus;
    if (p == LP.first) {
        deleteFirstPelanggan(LP, hapus);
    } else {
        adrPelanggan q = LP.first;
        while (q->next != p) {
            q = q->next;
        }
        deleteAfterPelanggan(LP, q, hapus);
    }
    dealokasiPelanggan(hapus);
}

void deleteCoffeeShopByID(ListCoffeeShop &LC, ListLoyalty &LL, string idCoffeeShop) {
    adrCoffeeShop c = findCoffeeShopByID(LC, idCoffeeShop);
    if (c == nullptr) {
        cout << "coffee shop tidak ditemukan" << endl;
        return;
    }

    adrLoyalty r = LL.first;
    while (r != nullptr) {
        adrLoyalty berikut = r->next;
        if (r->coffeeShop == c) {
            lepasLoyalty(LL, r);
            dealokasiLoyalty(r);
        }
        r = berikut;
    }

    adrCoffeeShop hapus;
    if (c == LC.first) {
        deleteFirstCoffeeShop(LC, hapus);
    } else if (c == LC.last) {
        deleteLastCoffeeShop(LC, hapus);
    } else {
        deleteAfterCoffeeShop(LC, c->prev, hapus);
    }
    dealokasiCoffeeShop(hapus);
}


void showCoffeeShopByPelanggan(ListLoyalty LL, adrPelanggan p) {
    bool ada = false;
    adrLoyalty r = LL.first;
    while (r != nullptr) {
        if (r->pelanggan == p) {
            cout << "  coffee shop: " << r->coffeeShop->info.nama
                 << " (" << r->coffeeShop->info.idCoffeeShop << ")";
            cout << ", member: " << r->info.noMember << ", " << r->info.levelMember
                 << ", " << r->info.statusKeanggotaan
                 << ", poin: " << r->info.totalPoin << endl;
            ada = true;
        }
        r = r->next;
    }
    if (!ada) {
        cout << "  belum jadi anggota coffee shop manapun" << endl;
    }
}

void showPelangganByCoffeeShop(ListLoyalty LL, adrCoffeeShop c) {
    bool ada = false;
    adrLoyalty r = LL.first;
    while (r != nullptr) {
        if (r->coffeeShop == c) {
            cout << "  pelanggan: " << r->pelanggan->info.nama
                 << " (" << r->pelanggan->info.idPelanggan << ")";
            cout << ", member: " << r->info.noMember << ", " << r->info.levelMember
                 << ", " << r->info.statusKeanggotaan
                 << ", poin: " << r->info.totalPoin << endl;
            ada = true;
        }
        r = r->next;
    }
    if (!ada) {
        cout << "  belum punya anggota" << endl;
    }
}

void showAllMLL(ListPelanggan LP, ListLoyalty LL) {
    if (isEmptyPelanggan(LP)) {
        cout << "data pelanggan masih kosong" << endl;
    }
    adrPelanggan p = LP.first;
    while (p != nullptr) {
        cout << "pelanggan: " << p->info.nama << " (" << p->info.idPelanggan << ")" << endl;
        showCoffeeShopByPelanggan(LL, p);
        cout << endl;
        p = p->next;
    }
}


int countCoffeeShopByPelanggan(ListLoyalty LL, adrPelanggan p) {
    int jumlah = 0;
    adrLoyalty r = LL.first;
    while (r != nullptr) {
        if (r->pelanggan == p) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

int countPelangganByCoffeeShop(ListLoyalty LL, adrCoffeeShop c) {
    int jumlah = 0;
    adrLoyalty r = LL.first;
    while (r != nullptr) {
        if (r->coffeeShop == c) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}


int hitungPoin(string levelMember, int totalBayar) {
    int poin = totalBayar / 10000;
    if (levelMember == "Gold") {
        return poin * 3;
    } else if (levelMember == "Silver") {
        return poin * 2;
    }
    return poin;
}

void tambahPoin(adrLoyalty R, int poin) {
    R->info.totalPoin = R->info.totalPoin + poin;
}
