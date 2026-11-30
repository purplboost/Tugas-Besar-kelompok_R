#include "coffeeshop.h"

void createListCoffeeShop(ListCoffeeShop &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyCoffeeShop(ListCoffeeShop L) {
    return (L.first == nullptr);
}

adrCoffeeShop alokasiCoffeeShop(infotypeCoffeeShop data) {
    adrCoffeeShop p = new elmCoffeeShop;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void dealokasiCoffeeShop(adrCoffeeShop &P) {
    delete P;
    P = nullptr;
}


void insertFirstCoffeeShop(ListCoffeeShop &L, adrCoffeeShop P) {
    if (isEmptyCoffeeShop(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertLastCoffeeShop(ListCoffeeShop &L, adrCoffeeShop P) {
    if (isEmptyCoffeeShop(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertAfterCoffeeShop(ListCoffeeShop &L, adrCoffeeShop Prec, adrCoffeeShop P) {
    if (Prec == L.last) {
        insertLastCoffeeShop(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}


void deleteFirstCoffeeShop(ListCoffeeShop &L, adrCoffeeShop &P) {
    if (isEmptyCoffeeShop(L)) {
        P = nullptr;
    } else if (L.first == L.last) {
        P = L.first;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }
}

void deleteLastCoffeeShop(ListCoffeeShop &L, adrCoffeeShop &P) {
    if (isEmptyCoffeeShop(L)) {
        P = nullptr;
    } else if (L.first == L.last) {
        P = L.last;
        L.first = nullptr;
        L.last = nullptr;
    } else {
        P = L.last;
        L.last = P->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfterCoffeeShop(ListCoffeeShop &L, adrCoffeeShop Prec, adrCoffeeShop &P) {
    P = Prec->next;
    if (P == nullptr) {
        return;
    }
    if (P == L.last) {
        deleteLastCoffeeShop(L, P);
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = nullptr;
        P->prev = nullptr;
    }
}


adrCoffeeShop findCoffeeShopByID(ListCoffeeShop L, string idCoffeeShop) {
    adrCoffeeShop p = L.first;
    while (p != nullptr) {
        if (p->info.idCoffeeShop == idCoffeeShop) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}


void showAllCoffeeShop(ListCoffeeShop L) {
    if (isEmptyCoffeeShop(L)) {
        cout << "data coffee shop masih kosong" << endl;
    }
    adrCoffeeShop p = L.first;
    while (p != nullptr) {
        cout << "coffee shop: " << p->info.nama << " (" << p->info.idCoffeeShop << ")";
        cout << ", " << p->info.alamat << ", kategori: " << p->info.kategori << endl;
        p = p->next;
    }
}
