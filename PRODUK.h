#ifndef PRODUK_H_INCLUDED
#define PRODUK_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;
/* List Child: Produk Keuangan (Singly Linked List, insert LAST) */
struct Produk {
    string kode;
    string nama;
    string jenis;   // Tabungan, Deposito, Kredit, Asuransi, dll.
    int bunga;   // persen per tahun
};

typedef struct ElmProduk *adrProduk;
struct ElmProduk {
    Produk info;
    adrProduk next;
};
struct ListProduk {
    adrProduk first;
};

void createListProduk(ListProduk &L);
/* I.S. sembarang
   F.S. terbentuk list produk kosong */

adrProduk createElmProduk(Produk data);
/* membuat elemen baru yang berisi data produk, mengembalikan alamat
   elemen tersebut dengan next = nullptr */

void insertLastProduk(ListProduk &L, adrProduk P);
/* I.S. list mungkin kosong, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada akhir list */

void deleteFirstProduk(ListProduk &L, adrProduk &P);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong, P adalah alamat elemen pertama sebelum
        dihapus, elemen pertama list hilang dan list mungkin menjadi kosong,
        jika list kosong maka P = nullptr */

void deleteAfterProduk(adrProduk Prec, adrProduk &P);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan
        Prec->next tidak nullptr
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list */

void deleteByKodeProduk(ListProduk &L, string kode, adrProduk &P);
/* I.S. list mungkin kosong
   F.S. jika ada elemen dengan info kode = kode, maka elemen dihapus dari
        list dan alamatnya disimpan di P, jika tidak ada maka P = nullptr */

void printProduk(ListProduk L);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list */

int countProduk(ListProduk L);
/* mengembalikan jumlah elemen pada list */


#endif // PRODUK_H_INCLUDED
