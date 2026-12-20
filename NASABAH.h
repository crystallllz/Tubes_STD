#ifndef NASABAH_H_INCLUDED
#define NASABAH_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;
/* List Parent: nasabah (Singly Linked List, insert FIRST) */
struct nasabah {
    string id;
    string nama;
    string kota;
    string telp;
};

typedef struct Elmnasabah *adrnasabah;
struct Elmnasabah {
    nasabah info;
    adrnasabah next;
};
struct Listnasabah {
    adrnasabah first;
};


void createListnasabah(Listnasabah &L);
/* I.S. sembarang
   F.S. terbentuk list nasabah kosong */

adrnasabah createElmnasabah(nasabah data);
/* membuat elemen baru yang berisi data nasabah, mengembalikan alamat
   elemen tersebut dengan next = nullptr */

void insertFirstnasabah(Listnasabah &L, adrnasabah P);
/* I.S. list mungkin kosong, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list */

void deleteFirstnasabah(Listnasabah &L, adrnasabah &P);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong, P adalah alamat elemen pertama sebelum
        dihapus, elemen pertama list hilang dan list mungkin menjadi kosong,
        jika list kosong maka P = nullptr */

void deleteLastnasabah(Listnasabah &L, adrnasabah &P);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong, P adalah alamat elemen terakhir sebelum
        dihapus, elemen terakhir list hilang dan list mungkin menjadi kosong,
        jika list kosong maka P = nullptr */

void deleteAfternasabah(adrnasabah Prec, adrnasabah &P);
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan
        Prec->next tidak nullptr
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list */

void deleteByIdnasabah(Listnasabah &L, string id, adrnasabah &P);
/* I.S. list mungkin kosong
   F.S. jika ada elemen dengan info id = id, maka elemen dihapus dari list
        dan alamatnya disimpan di P, jika tidak ada maka P = nullptr */

void printnasabah(Listnasabah L);
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list */

int countnasabah(Listnasabah L);
/* mengembalikan jumlah elemen pada list */


#endif // NASABAH_H_INCLUDED
