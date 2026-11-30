#include "pelanggan.h"

void createListPelanggan(ListPelanggan &L) {
    L.first = nullptr;
}

bool isEmptyPelanggan(ListPelanggan L) {
    return (L.first == nullptr);
}

adrPelanggan alokasiPelanggan(infotypePelanggan data) {
    adrPelanggan p = new elmPelanggan;
    p->info = data;
    p->next = nullptr;
    return p;
}

void dealokasiPelanggan(adrPelanggan &P) {
    delete P;
    P = nullptr;
}


void insertFirstPelanggan(ListPelanggan &L, adrPelanggan P) {
    P->next = L.first;
    L.first = P;
}

void insertLastPelanggan(ListPelanggan &L, adrPelanggan P) {
    if (isEmptyPelanggan(L)) {
        L.first = P;
    } else {
        adrPelanggan q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = P;
    }
}

void insertAfterPelanggan(ListPelanggan &L, adrPelanggan Prec, adrPelanggan P) {
    P->next = Prec->next;
    Prec->next = P;
}


void deleteFirstPelanggan(ListPelanggan &L, adrPelanggan &P) {
    if (isEmptyPelanggan(L)) {
        P = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
}

void deleteLastPelanggan(ListPelanggan &L, adrPelanggan &P) {
    if (isEmptyPelanggan(L)) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        adrPelanggan q = L.first;
        while (q->next->next != nullptr) {
            q = q->next;
        }
        P = q->next;
        q->next = nullptr;
    }
}

void deleteAfterPelanggan(ListPelanggan &L, adrPelanggan Prec, adrPelanggan &P) {
    P = Prec->next;
    if (P != nullptr) {
        Prec->next = P->next;
        P->next = nullptr;
    }
}


adrPelanggan findPelangganByID(ListPelanggan L, string idPelanggan) {
    adrPelanggan p = L.first;
    while (p != nullptr) {
        if (p->info.idPelanggan == idPelanggan) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}


void showAllPelanggan(ListPelanggan L) {
    if (isEmptyPelanggan(L)) {
        cout << "data pelanggan masih kosong" << endl;
    }
    adrPelanggan p = L.first;
    while (p != nullptr) {
        cout << "pelanggan: " << p->info.nama << " (" << p->info.idPelanggan << ")";
        cout << ", telp: " << p->info.noTelepon << endl;
        p = p->next;
    }
}
