#include "BST.h"

void createBST(adrnode &root) {
/* I.S. sembarang
   F.S. terbentuk tree kosong */
    root = nullptr;
}


adrnode createnodeBST(adrnasabah n) {
/* membuat node baru yang menunjuk nasabah n, mengembalikan alamat node
   tersebut dengan left = right = nullptr */
    adrnode P = new nodeBST;
    P->nasabah = n;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}


void insertBST(adrnode &root, adrnasabah n) {
/* I.S. tree bisa saja kosong, n sudah dialokasikan
   F.S. memasukkan n ke dalam tree terurut berdasarkan id nasabah, jika id
        sudah ada maka tree tidak berubah */
    if (root == nullptr) {
        root = createnodeBST(n);
    } else if (n->info.id < root->nasabah->info.id) {
        insertBST(root->left, n);
    } else if (n->info.id > root->nasabah->info.id) {
        insertBST(root->right, n);
    }
}


adrnasabah searchBST(adrnode root, string id) {
/* mencari nasabah dengan id = id pada tree, mengembalikan alamat nasabah
   tersebut dan nullptr jika tidak ada */
    adrnasabah hasil = nullptr;
    if (root != nullptr) {
        if (id == root->nasabah->info.id) {
            hasil = root->nasabah;
        } else if (id < root->nasabah->info.id) {
            hasil = searchBST(root->left, id);
        } else {
            hasil = searchBST(root->right, id);
        }
    }
    return hasil;
}


void deleteBST(adrnode &root, string id) {
/* I.S. tree bisa saja kosong
   F.S. jika ada node dengan id = id maka node dihapus dari tree dan tree
        tetap terurut, jika tidak ada maka tree tidak berubah */
    if (root != nullptr) {
        if (id < root->nasabah->info.id) {
            deleteBST(root->left, id);
        } else if (id > root->nasabah->info.id) {
            deleteBST(root->right, id);
        } else {
            if (root->left == nullptr) {
                adrnode t = root;
                root = root->right;
                delete t;
            } else if (root->right == nullptr) {
                adrnode t = root;
                root = root->left;
                delete t;
            } else {
                adrnode s = root->right;
                while (s->left != nullptr) {
                    s = s->left;
                }
                root->nasabah = s->nasabah;
                deleteBST(root->right, s->nasabah->info.id);
            }
        }
    }
}


void inOrderBST(adrnode root) {
/* I.S. tree bisa saja kosong
   F.S. jika tree tidak kosong menampilkan nasabah terurut naik berdasarkan id */
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << "[" << root->nasabah->info.id << "] " << root->nasabah->info.nama
             << " | " << root->nasabah->info.kota << endl;
        inOrderBST(root->right);
    }
}


int countBST(adrnode root) {
/* mengembalikan jumlah node pada tree */
    int n = 0;
    if (root != nullptr) {
        n = 1 + countBST(root->left) + countBST(root->right);
    }
    return n;
}


int heightBST(adrnode root) {
/* mengembalikan tinggi tree, tree kosong bernilai 0 */
    int h = 0;
    if (root != nullptr) {
        int hl = heightBST(root->left);
        int hr = heightBST(root->right);
        if (hl > hr) {
            h = 1 + hl;
        } else {
            h = 1 + hr;
        }
    }
    return h;
}


void createBSTproduk(adrnodeProduk &root) {
/* I.S. sembarang
   F.S. terbentuk tree produk kosong */
    root = nullptr;
}


adrnodeProduk createnodeBSTproduk(adrProduk p) {
/* membuat node baru yang menunjuk produk p, mengembalikan alamat node
   tersebut dengan left = right = nullptr */
    adrnodeProduk q = new nodeProduk;
    q->produk = p;
    q->left = nullptr;
    q->right = nullptr;
    return q;
}


void insertBSTproduk(adrnodeProduk &root, adrProduk p) {
/* I.S. tree bisa saja kosong, p sudah dialokasikan
   F.S. memasukkan p ke dalam tree terurut berdasarkan kode produk, jika kode
        sudah ada maka tree tidak berubah */
    if (root == nullptr) {
        root = createnodeBSTproduk(p);
    } else if (p->info.kode < root->produk->info.kode) {
        insertBSTproduk(root->left, p);
    } else if (p->info.kode > root->produk->info.kode) {
        insertBSTproduk(root->right, p);
    }
}


adrProduk searchBSTproduk(adrnodeProduk root, string kode) {
/* mencari produk dengan kode = kode pada tree, mengembalikan alamat produk
   tersebut dan nullptr jika tidak ada */
    adrProduk hasil = nullptr;
    if (root != nullptr) {
        if (kode == root->produk->info.kode) {
            hasil = root->produk;
        } else if (kode < root->produk->info.kode) {
            hasil = searchBSTproduk(root->left, kode);
        } else {
            hasil = searchBSTproduk(root->right, kode);
        }
    }
    return hasil;
}


void deleteBSTproduk(adrnodeProduk &root, string kode) {
/* I.S. tree bisa saja kosong
   F.S. jika ada node dengan kode = kode maka node dihapus dari tree dan
        tree tetap terurut, jika tidak ada maka tree tidak berubah */
    if (root != nullptr) {
        if (kode < root->produk->info.kode) {
            deleteBSTproduk(root->left, kode);
        } else if (kode > root->produk->info.kode) {
            deleteBSTproduk(root->right, kode);
        } else {
            if (root->left == nullptr) {
                adrnodeProduk t = root;
                root = root->right;
                delete t;
            } else if (root->right == nullptr) {
                adrnodeProduk t = root;
                root = root->left;
                delete t;
            } else {
                adrnodeProduk s = root->right;
                while (s->left != nullptr) {
                    s = s->left;
                }
                root->produk = s->produk;
                deleteBSTproduk(root->right, s->produk->info.kode);
            }
        }
    }
}


void inOrderBSTproduk(adrnodeProduk root) {
/* I.S. tree bisa saja kosong
   F.S. jika tree tidak kosong menampilkan produk terurut naik berdasarkan kode */
    if (root != nullptr) {
        inOrderBSTproduk(root->left);
        cout << "[" << root->produk->info.kode << "] " << root->produk->info.nama
             << " | " << root->produk->info.jenis << endl;
        inOrderBSTproduk(root->right);
    }
}
