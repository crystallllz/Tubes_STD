#include "PRODUK.h"

void createListProduk(ListProduk &L){
/* I.S. sembarang
   F.S. terbentuk list produk kosong */
   L.first = nullptr;
}

adrProduk createElmProduk(Produk data){
/* membuat elemen baru yang berisi data produk, mengembalikan alamat
   elemen tersebut dengan next = nullptr */
    adrProduk P= new ElmProduk;
    P->info = data;
    P->next = nullptr;
    return P;
}
void insertLastProduk(ListProduk &L, adrProduk P){
/* I.S. list mungkin kosong, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada akhir list */
     P->next = nullptr;

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrProduk Q = L.first;

        while (Q->next != nullptr) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

void deleteFirstProduk(ListProduk &L, adrProduk &P){
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong, P adalah alamat elemen pertama sebelum
        dihapus, elemen pertama list hilang dan list mungkin menjadi kosong,
        jika list kosong maka P = nullptr */
    P = L.first;
    if (P != nullptr) {
        L.first = P->next;
        P->next = nullptr;
    }
}

void deleteAfterProduk(adrProduk Prec, adrProduk &P){
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan
        Prec->next tidak nullptr
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list */
    P = Prec->next;
    Prec->next = P->next;
    P->next = nullptr;
}

void deleteByKodeProduk(ListProduk &L, string kode, adrProduk &P){
/* I.S. list mungkin kosong
   F.S. jika ada elemen dengan info kode = kode, maka elemen dihapus dari
        list dan alamatnya disimpan di P, jika tidak ada maka P = nullptr */
     P = nullptr;
     if (L.first != nullptr) {
        if (L.first->info.kode == kode) {
            deleteFirstProduk(L, P);
        } else {
            adrProduk Q = L.first;
            while (Q->next != nullptr && Q->next->info.kode != kode) {
                Q = Q->next;
            }
            if (Q->next != nullptr) {
                deleteAfterProduk(Q, P);
            }
        }
    }
}

void printProduk(ListProduk L){
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list */
   adrProduk Q = L.first;
   if (Q == nullptr) {
        cout << "(Belum ada Produk)" << endl;
    }
    while (Q != nullptr) {
        cout << "[" << Q->info.kode << "] " << Q->info.nama
             << " | " << Q->info.jenis << " | " << Q->info.bunga << endl;
        Q = Q->next;
    }
}

int countProduk(ListProduk L){
/* mengembalikan jumlah elemen pada list */
    int n = 0;
    adrProduk Q = L.first;
    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }
    return n;
}
