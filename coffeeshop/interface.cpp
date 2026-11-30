#include "interface.h"

string bacaBaris(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

int bacaAngka(string label) {
    string s = bacaBaris(label);
    return atoi(s.c_str());
}


void menuUtama(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL, BST &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl;
        cout << "=== POIN.IN - COFFEE SHOP LOYALTY ===" << endl;
        cout << "1. kelola pelanggan" << endl;
        cout << "2. kelola coffee shop" << endl;
        cout << "3. keanggotaan loyalty" << endl;
        cout << "4. transaksi" << endl;
        cout << "0. keluar" << endl;
        pilih = bacaAngka("pilih: ");

        if (pilih == 1) {
            menuPelanggan(LP, LL);
        } else if (pilih == 2) {
            menuCoffeeShop(LC, LL);
        } else if (pilih == 3) {
            menuLoyalty(LP, LC, LL);
        } else if (pilih == 4) {
            menuTransaksi(LP, LC, LL, T);
        } else if (pilih != 0) {
            cout << "menu tidak ada" << endl;
        }
    }
    cout << "sampai jumpa" << endl;
}


void menuPelanggan(ListPelanggan &LP, ListLoyalty &LL) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl;
        cout << "--- kelola pelanggan ---" << endl;
        cout << "1. tambah pelanggan" << endl;
        cout << "2. tampilkan semua pelanggan" << endl;
        cout << "3. cari pelanggan" << endl;
        cout << "4. hapus pelanggan" << endl;
        cout << "0. kembali" << endl;
        pilih = bacaAngka("pilih: ");

        if (pilih == 1) {
            infotypePelanggan x;
            x.idPelanggan = bacaBaris("id pelanggan: ");
            if (findPelangganByID(LP, x.idPelanggan) != nullptr) {
                cout << "id sudah dipakai" << endl;
            } else {
                x.nama = bacaBaris("nama: ");
                x.noTelepon = bacaBaris("no telepon: ");
                insertLastPelanggan(LP, alokasiPelanggan(x));
                cout << "pelanggan ditambahkan" << endl;
            }
        } else if (pilih == 2) {
            showAllPelanggan(LP);
        } else if (pilih == 3) {
            adrPelanggan p = findPelangganByID(LP, bacaBaris("id pelanggan: "));
            if (p == nullptr) {
                cout << "pelanggan tidak ditemukan" << endl;
            } else {
                cout << "pelanggan: " << p->info.nama << " (" << p->info.idPelanggan << ")";
                cout << ", telp: " << p->info.noTelepon << endl;
                showCoffeeShopByPelanggan(LL, p);
            }
        } else if (pilih == 4) {
            string id = bacaBaris("id pelanggan: ");
            if (findPelangganByID(LP, id) == nullptr) {
                cout << "pelanggan tidak ditemukan" << endl;
            } else {
                deletePelangganByID(LP, LL, id);
                cout << "pelanggan dan keanggotaannya dihapus" << endl;
            }
        } else if (pilih != 0) {
            cout << "menu tidak ada" << endl;
        }
    }
}


void menuCoffeeShop(ListCoffeeShop &LC, ListLoyalty &LL) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl;
        cout << "--- kelola coffee shop ---" << endl;
        cout << "1. tambah coffee shop" << endl;
        cout << "2. tampilkan semua coffee shop" << endl;
        cout << "3. cari coffee shop" << endl;
        cout << "4. hapus coffee shop" << endl;
        cout << "0. kembali" << endl;
        pilih = bacaAngka("pilih: ");

        if (pilih == 1) {
            infotypeCoffeeShop x;
            x.idCoffeeShop = bacaBaris("id coffee shop: ");
            if (findCoffeeShopByID(LC, x.idCoffeeShop) != nullptr) {
                cout << "id sudah dipakai" << endl;
            } else {
                x.nama = bacaBaris("nama: ");
                x.alamat = bacaBaris("alamat: ");
                x.kategori = bacaBaris("kategori: ");
                insertLastCoffeeShop(LC, alokasiCoffeeShop(x));
                cout << "coffee shop ditambahkan" << endl;
            }
        } else if (pilih == 2) {
            showAllCoffeeShop(LC);
        } else if (pilih == 3) {
            adrCoffeeShop c = findCoffeeShopByID(LC, bacaBaris("id coffee shop: "));
            if (c == nullptr) {
                cout << "coffee shop tidak ditemukan" << endl;
            } else {
                cout << "coffee shop: " << c->info.nama << " (" << c->info.idCoffeeShop << ")";
                cout << ", " << c->info.alamat << ", kategori: " << c->info.kategori << endl;
                showPelangganByCoffeeShop(LL, c);
            }
        } else if (pilih == 4) {
            string id = bacaBaris("id coffee shop: ");
            if (findCoffeeShopByID(LC, id) == nullptr) {
                cout << "coffee shop tidak ditemukan" << endl;
            } else {
                deleteCoffeeShopByID(LC, LL, id);
                cout << "coffee shop dan keanggotaannya dihapus" << endl;
            }
        } else if (pilih != 0) {
            cout << "menu tidak ada" << endl;
        }
    }
}


void menuLoyalty(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl;
        cout << "--- keanggotaan loyalty ---" << endl;
        cout << "1. daftarkan member" << endl;
        cout << "2. hapus keanggotaan" << endl;
        cout << "3. coffee shop milik 1 pelanggan" << endl;
        cout << "4. anggota 1 coffee shop" << endl;
        cout << "5. tampilkan semua (pelanggan + coffee shop)" << endl;
        cout << "0. kembali" << endl;
        pilih = bacaAngka("pilih: ");

        if (pilih == 1) {
            adrPelanggan p = findPelangganByID(LP, bacaBaris("id pelanggan: "));
            adrCoffeeShop c = findCoffeeShopByID(LC, bacaBaris("id coffee shop: "));
            if (p == nullptr || c == nullptr) {
                cout << "pelanggan atau coffee shop tidak ditemukan" << endl;
            } else {
                infotypeLoyalty x;
                x.noMember = bacaBaris("no member: ");
                x.tanggalBergabung = bacaBaris("tanggal bergabung (YYYY-MM-DD): ");
                x.levelMember = bacaBaris("level (Bronze/Silver/Gold): ");
                x.totalPoin = 0;
                x.statusKeanggotaan = "Aktif";
                if (x.levelMember != "Bronze" && x.levelMember != "Silver" && x.levelMember != "Gold") {
                    cout << "level tidak valid" << endl;
                } else if (connectLoyalty(LL, p, c, x)) {
                    cout << "member berhasil didaftarkan" << endl;
                } else {
                    cout << "pelanggan sudah jadi member di coffee shop itu" << endl;
                }
            }
        } else if (pilih == 2) {
            adrPelanggan p = findPelangganByID(LP, bacaBaris("id pelanggan: "));
            adrCoffeeShop c = findCoffeeShopByID(LC, bacaBaris("id coffee shop: "));
            if (disconnectLoyalty(LL, p, c)) {
                cout << "keanggotaan dihapus" << endl;
            } else {
                cout << "keanggotaan tidak ditemukan" << endl;
            }
        } else if (pilih == 3) {
            adrPelanggan p = findPelangganByID(LP, bacaBaris("id pelanggan: "));
            if (p == nullptr) {
                cout << "pelanggan tidak ditemukan" << endl;
            } else {
                showCoffeeShopByPelanggan(LL, p);
                cout << "jumlah: " << countCoffeeShopByPelanggan(LL, p) << endl;
            }
        } else if (pilih == 4) {
            adrCoffeeShop c = findCoffeeShopByID(LC, bacaBaris("id coffee shop: "));
            if (c == nullptr) {
                cout << "coffee shop tidak ditemukan" << endl;
            } else {
                showPelangganByCoffeeShop(LL, c);
                cout << "jumlah: " << countPelangganByCoffeeShop(LL, c) << endl;
            }
        } else if (pilih == 5) {
            showAllMLL(LP, LL);
        } else if (pilih != 0) {
            cout << "menu tidak ada" << endl;
        }
    }
}


void menuTransaksi(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL, BST &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl;
        cout << "--- transaksi ---" << endl;
        cout << "1. transaksi baru" << endl;
        cout << "2. tampilkan semua transaksi (urut tanggal)" << endl;
        cout << "3. cari transaksi by tanggal" << endl;
        cout << "4. hapus transaksi by tanggal" << endl;
        cout << "5. info BST" << endl;
        cout << "0. kembali" << endl;
        pilih = bacaAngka("pilih: ");

        if (pilih == 1) {
            infotypeTransaksi x;
            x.idPelanggan = bacaBaris("id pelanggan: ");
            x.idCoffeeShop = bacaBaris("id coffee shop: ");
            x.tanggal = bacaBaris("tanggal (YYYY-MM-DD): ");
            x.jumlahMenu = bacaAngka("jumlah menu: ");
            if (x.jumlahMenu < 1 || x.jumlahMenu > MAX_MENU) {
                cout << "jumlah menu harus 1 sampai " << MAX_MENU << endl;
            } else if (x.tanggal.length() != 10) {
                cout << "format tanggal salah" << endl;
            } else {
                for (int i = 0; i < x.jumlahMenu; i++) {
                    x.daftarMenu[i] = bacaBaris("menu " + to_string(i + 1) + ": ");
                }
                x.totalBayar = bacaAngka("total bayar: ");
                x.promoDigunakan = bacaBaris("promo (kosongkan kalau tidak ada): ");
                if (x.promoDigunakan == "") {
                    x.promoDigunakan = "-";
                }
                x.poinDiperoleh = 0;

                if (prosesTransaksi(LP, LC, LL, T, x)) {
                    cout << "transaksi berhasil, poin didapat: " << x.poinDiperoleh << endl;
                } else {
                    cout << "transaksi gagal, pelanggan harus jadi anggota aktif di coffee shop itu" << endl;
                }
            }
        } else if (pilih == 2) {
            if (T == nullptr) {
                cout << "belum ada transaksi" << endl;
            } else {
                inOrder(T);
            }
        } else if (pilih == 3) {
            adrTransaksi p = findTransaksi(T, bacaBaris("tanggal (YYYY-MM-DD): "));
            if (p == nullptr) {
                cout << "transaksi tidak ditemukan" << endl;
            } else {
                showInfoTransaksi(p);
            }
        } else if (pilih == 4) {
            string tgl = bacaBaris("tanggal (YYYY-MM-DD): ");
            if (findTransaksi(T, tgl) == nullptr) {
                cout << "transaksi tidak ditemukan" << endl;
            } else {
                deleteTransaksi(T, tgl);
                cout << "transaksi dihapus" << endl;
            }
        } else if (pilih == 5) {
            if (T == nullptr) {
                cout << "BST masih kosong" << endl;
            } else {
                cout << "jumlah transaksi: " << countTransaksi(T) << endl;
                cout << "tinggi BST: " << heightBST(T) << endl;
                cout << "tanggal paling awal: " << minTransaksi(T)->info.tanggal << endl;
                cout << "tanggal paling akhir: " << maxTransaksi(T)->info.tanggal << endl;
            }
        } else if (pilih != 0) {
            cout << "menu tidak ada" << endl;
        }
    }
}
