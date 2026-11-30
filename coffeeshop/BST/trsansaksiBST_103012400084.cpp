#include "transaksiBST.h"

void createBST(BST &root) {
    root = nullptr;
}

adrTransaksi alokasiTransaksi(infotypeTransaksi data) {
    adrTransaksi p = new nodeTransaksi;
    p->info = data;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void dealokasiTransaksi(adrTransaksi &P) {
    delete P;
    P = nullptr;
}


void insertTransaksi(BST &root, adrTransaksi P) {
    if (root == nullptr) {
        root = P;
    } else if (P->info.tanggal < root->info.tanggal) {
        insertTransaksi(root->left, P);
    } else {
        insertTransaksi(root->right, P);
    }
}


adrTransaksi findTransaksi(BST root, string tanggal) {
    if (root == nullptr) {
        return nullptr;
    } else if (tanggal == root->info.tanggal) {
        return root;
    } else if (tanggal < root->info.tanggal) {
        return findTransaksi(root->left, tanggal);
    } else {
        return findTransaksi(root->right, tanggal);
    }
}


adrTransaksi minTransaksi(BST root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

adrTransaksi maxTransaksi(BST root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->right != nullptr) {
        root = root->right;
    }
    return root;
}


void deleteTransaksi(BST &root, string tanggal) {
    if (root == nullptr) {
        return;
    }
    if (tanggal < root->info.tanggal) {
        deleteTransaksi(root->left, tanggal);
    } else if (tanggal > root->info.tanggal) {
        deleteTransaksi(root->right, tanggal);
    } else {
        adrTransaksi p = root;
        if (root->left == nullptr) {
            root = root->right;
            dealokasiTransaksi(p);
        } else if (root->right == nullptr) {
            root = root->left;
            dealokasiTransaksi(p);
        } else {
            // dua anak: ganti isinya pakai node terkecil di kanan, terus hapus node itu
            adrTransaksi q = minTransaksi(root->right);
            root->info = q->info;
            deleteTransaksi(root->right, q->info.tanggal);
        }
    }
}


void showInfoTransaksi(adrTransaksi P) {
    cout << "tanggal: " << P->info.tanggal << ", pelanggan: " << P->info.idPelanggan
         << ", coffee shop: " << P->info.idCoffeeShop << endl;
    cout << "  menu: ";
    for (int i = 0; i < P->info.jumlahMenu; i++) {
        cout << P->info.daftarMenu[i] << ", ";
    }
    cout << endl;
    cout << "  total: " << P->info.totalBayar << ", poin: " << P->info.poinDiperoleh
         << ", promo: " << P->info.promoDigunakan << endl;
}


void inOrder(BST root) {
    if (root != nullptr) {
        inOrder(root->left);
        showInfoTransaksi(root);
        inOrder(root->right);
    }
}

void preOrder(BST root) {
    if (root != nullptr) {
        showInfoTransaksi(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(BST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        showInfoTransaksi(root);
    }
}


int countTransaksi(BST root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countTransaksi(root->left) + countTransaksi(root->right);
}

int heightBST(BST root) {
    if (root == nullptr) {
        return 0;
    }
    int kiri = heightBST(root->left);
    int kanan = heightBST(root->right);
    if (kiri > kanan) {
        return kiri + 1;
    }
    return kanan + 1;
}
