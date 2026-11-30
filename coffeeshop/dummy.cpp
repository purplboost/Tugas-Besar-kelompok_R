#include "dummy.h"

static void dummyPelanggan(ListPelanggan &LP, string id, string nama, string telp) {
    infotypePelanggan x;
    x.idPelanggan = id;
    x.nama = nama;
    x.noTelepon = telp;
    insertLastPelanggan(LP, alokasiPelanggan(x));
}

static void dummyCoffeeShop(ListCoffeeShop &LC, string id, string nama, string alamat, string kategori) {
    infotypeCoffeeShop x;
    x.idCoffeeShop = id;
    x.nama = nama;
    x.alamat = alamat;
    x.kategori = kategori;
    insertLastCoffeeShop(LC, alokasiCoffeeShop(x));
}

static void dummyMember(ListPelanggan LP, ListCoffeeShop LC, ListLoyalty &LL,
                        string idP, string idC, string noMember,
                        string tanggal, string level, string status) {
    infotypeLoyalty x;
    x.noMember = noMember;
    x.tanggalBergabung = tanggal;
    x.levelMember = level;
    x.totalPoin = 0;
    x.statusKeanggotaan = status;
    connectLoyalty(LL, findPelangganByID(LP, idP), findCoffeeShopByID(LC, idC), x);
}

// menu2 dikosongkan kalau cuma pesan 1 menu
static void dummyTransaksi(ListPelanggan LP, ListCoffeeShop LC, ListLoyalty &LL, BST &T,
                           string idP, string idC, string tanggal,
                           string menu1, string menu2, int total, string promo) {
    infotypeTransaksi x;
    x.idPelanggan = idP;
    x.idCoffeeShop = idC;
    x.tanggal = tanggal;
    x.daftarMenu[0] = menu1;
    x.jumlahMenu = 1;
    if (menu2 != "") {
        x.daftarMenu[1] = menu2;
        x.jumlahMenu = 2;
    }
    x.totalBayar = total;
    x.promoDigunakan = promo;
    x.poinDiperoleh = 0;
    prosesTransaksi(LP, LC, LL, T, x);
}


void isiDataDummy(ListPelanggan &LP, ListCoffeeShop &LC, ListLoyalty &LL, BST &T) {
    // pelanggan
    dummyPelanggan(LP, "PLG01", "Andi Saputra", "081234560001");
    dummyPelanggan(LP, "PLG02", "Budi Santoso", "081234560002");
    dummyPelanggan(LP, "PLG03", "Citra Lestari", "081234560003");
    dummyPelanggan(LP, "PLG04", "Dinda Putri", "081234560004");
    dummyPelanggan(LP, "PLG05", "Eko Pratama", "081234560005");

    // coffee shop
    dummyCoffeeShop(LC, "CF01", "Kopi Senja", "Jl. Dago No. 12", "Cafe");
    dummyCoffeeShop(LC, "CF02", "Bean Hub", "Jl. Braga No. 7", "Roastery");
    dummyCoffeeShop(LC, "CF03", "Ruang Kopi", "Jl. Cihampelas No. 45", "Cafe");
    dummyCoffeeShop(LC, "CF04", "Kopi Lokal", "Jl. Asia Afrika No. 3", "Kedai");

    // keanggotaan (relasi)
    dummyMember(LP, LC, LL, "PLG01", "CF01", "M001", "2025-01-10", "Gold", "Aktif");
    dummyMember(LP, LC, LL, "PLG01", "CF02", "M002", "2025-03-22", "Silver", "Aktif");
    dummyMember(LP, LC, LL, "PLG02", "CF02", "M003", "2025-02-14", "Bronze", "Aktif");
    dummyMember(LP, LC, LL, "PLG03", "CF03", "M004", "2025-05-05", "Silver", "Aktif");
    dummyMember(LP, LC, LL, "PLG03", "CF04", "M005", "2025-06-18", "Bronze", "Nonaktif");
    dummyMember(LP, LC, LL, "PLG04", "CF04", "M006", "2025-07-01", "Bronze", "Aktif");
    dummyMember(LP, LC, LL, "PLG05", "CF01", "M007", "2025-08-09", "Bronze", "Aktif");

    // transaksi, tanggalnya sengaja diacak biar BST-nya kelihatan
    dummyTransaksi(LP, LC, LL, T, "PLG01", "CF01", "2026-03-15", "Latte", "Croissant", 58000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG02", "CF02", "2026-01-20", "Americano", "", 30000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG01", "CF01", "2026-05-02", "Cappuccino", "Brownie", 65000, "Diskon 10%");
    dummyTransaksi(LP, LC, LL, T, "PLG03", "CF03", "2026-02-11", "Matcha Latte", "", 35000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG04", "CF04", "2026-04-08", "Kopi Susu", "Roti Bakar", 42000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG05", "CF01", "2026-03-15", "Espresso", "", 22000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG01", "CF02", "2026-06-25", "Flat White", "Cheesecake", 78000, "Gratis Minuman");
    dummyTransaksi(LP, LC, LL, T, "PLG02", "CF02", "2026-07-30", "Es Kopi Gula Aren", "", 28000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG03", "CF03", "2026-09-12", "Caramel Latte", "Donat", 55000, "-");
    dummyTransaksi(LP, LC, LL, T, "PLG04", "CF04", "2026-10-03", "Americano", "", 25000, "-");
}
