#ifndef RELASI_H_INCLUDED
#define RELASI_H_INCLUDED
#include <iostream>
#include <string>
#include "nasabah.h"
#include "produk.h"
using namespace std;

/* List Relasi (n to M): menghubungkan nasabah <-> Produk (insert FIRST)
   Elemen relasi menyimpan pointer ke parent & child, plus atribut tambahan. */
struct Relasi {
    adrnasabah nasabah;
    adrProduk produk;
    string tanggal;   // tanggal pembukaan
    int saldo;     // saldo / nominal pinjaman
    string status;    // Aktif / nonaktif
};

typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    Relasi info;
    adrRelasi next;
};
struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
/* I.S. sembarang
   F.S. terbentuk list relasi kosong */

adrRelasi createElmRelasi(Relasi data);
/* membuat elemen relasi baru, mengembalikan alamat elemen tersebut
   dengan next = nullptr */

void insertFirstRelasi(ListRelasi &L, adrRelasi P);
/* I.S. list mungkin kosong, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list */

adrRelasi findRelasi(ListRelasi L, adrnasabah n, adrProduk P);
/* mencari relasi antara nasabah n dan produk P, mengembalikan alamat
   elemen relasi tersebut dan nullptr jika belum ada */

void deleteRelasi(ListRelasi &L, adrnasabah n, adrProduk P, bool &berhasil);
/* I.S. list mungkin kosong
   F.S. jika relasi antara n dan P ada, maka elemen relasi dihapus dari list
        dan di-dealokasi, berhasil = true, jika tidak ada maka list tidak
        berubah dan berhasil = false */

void deleteRelasiBynasabah(ListRelasi &L, adrnasabah n);
/* I.S. list mungkin kosong
   F.S. semua elemen relasi milik nasabah n dihapus dari list dan
        di-dealokasi */

void deleteRelasiByProduk(ListRelasi &L, adrProduk P);
/* I.S. list mungkin kosong
   F.S. semua elemen relasi yang memuat produk P dihapus dari list dan
        di-dealokasi */

int countRelasi(ListRelasi L);
/* mengembalikan jumlah elemen relasi pada list */

int countRelasinasabah(ListRelasi L, adrnasabah n);
/* mengembalikan jumlah produk yang dimiliki nasabah n */

int countRelasiProduk(ListRelasi L, adrProduk P);
/* mengembalikan jumlah nasabah yang memiliki produk P */

int totalSaldonasabah(ListRelasi L, adrnasabah n);
/* mengembalikan jumlah saldo dari semua produk milik nasabah n */

void printRelasi(ListRelasi L);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list */



#endif // RELASI_H_INCLUDED
