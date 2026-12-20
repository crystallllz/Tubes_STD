#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include <iostream>
#include <string>
#include "nasabah.h"
#include "produk.h"
using namespace std;

/* Binary Search Tree: indeks nasabah berdasarkan ID
   node hanya menyimpan pointer ke elemen nasabah di list parent,
   sehingga pencarian nasabah cukup O(log n) rata-rata. */
typedef struct nodeBST *adrnode;
struct nodeBST {
    adrnasabah nasabah;
    adrnode left;
    adrnode right;
};

void createBST(adrnode &root);
/* I.S. sembarang
   F.S. terbentuk tree kosong */

adrnode createnodeBST(adrnasabah n);
/* membuat node baru yang menunjuk nasabah n, mengembalikan alamat node
   tersebut dengan left = right = nullptr */

void insertBST(adrnode &root, adrnasabah n);
/* I.S. tree bisa saja kosong, n sudah dialokasikan
   F.S. memasukkan n ke dalam tree terurut berdasarkan id nasabah (lebih
        kecil ke kiri, lebih besar ke kanan), jika id sudah ada maka tree
        tidak berubah */

adrnasabah searchBST(adrnode root, string id);
/* mencari nasabah dengan id = id pada tree, mengembalikan alamat nasabah
   tersebut dan nullptr jika tidak ada */

void deleteBST(adrnode &root, string id);
/* I.S. tree bisa saja kosong
   F.S. jika ada node dengan id = id maka node dihapus dari tree dan tree
        tetap terurut, jika tidak ada maka tree tidak berubah */

void inOrderBST(adrnode root);
/* I.S. tree bisa saja kosong
   F.S. jika tree tidak kosong menampilkan tree secara InOrder sehingga
        nasabah tampil terurut naik berdasarkan id */

int countBST(adrnode root);
/* mengembalikan jumlah node pada tree */

int heightBST(adrnode root);
/* mengembalikan tinggi tree, tree kosong bernilai 0 */

typedef struct nodeProduk *adrnodeProduk;
struct nodeProduk {
    adrProduk produk;
    adrnodeProduk left;
    adrnodeProduk right;
};

void createBSTproduk(adrnodeProduk &root);
/* I.S. sembarang
   F.S. terbentuk tree produk kosong */

adrnodeProduk createnodeBSTproduk(adrProduk p);
/* membuat node baru yang menunjuk produk p, mengembalikan alamat node
   tersebut dengan left = right = nullptr */

void insertBSTproduk(adrnodeProduk &root, adrProduk p);
/* I.S. tree bisa saja kosong, p sudah dialokasikan
   F.S. memasukkan p ke dalam tree terurut berdasarkan kode produk, jika kode
        sudah ada maka tree tidak berubah */

adrProduk searchBSTproduk(adrnodeProduk root, string kode);
/* mencari produk dengan kode = kode pada tree, mengembalikan alamat produk
   tersebut dan nullptr jika tidak ada */

void deleteBSTproduk(adrnodeProduk &root, string kode);
/* I.S. tree bisa saja kosong
   F.S. jika ada node dengan kode = kode maka node dihapus dari tree dan
        tree tetap terurut, jika tidak ada maka tree tidak berubah */

void inOrderBSTproduk(adrnodeProduk root);
/* I.S. tree bisa saja kosong
   F.S. jika tree tidak kosong menampilkan produk terurut naik berdasarkan kode */


#endif // BST_H_INCLUDED
