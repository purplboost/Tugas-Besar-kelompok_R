#include "interface.h"
#include "dummy.h"

int main() {
    ListPelanggan LP;
    ListCoffeeShop LC;
    ListLoyalty LL;
    BST T;

    createListPelanggan(LP);
    createListCoffeeShop(LC);
    createListLoyalty(LL);
    createBST(T);

    isiDataDummy(LP, LC, LL, T);
    menuUtama(LP, LC, LL, T);

    return 0;
}
