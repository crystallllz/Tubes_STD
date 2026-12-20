#include "NASABAH.h"

void createListnasabah(Listnasabah &L){
/* I.S. sembarang
   F.S. terbentuk list nasabah kosong */
    L.first = nullptr;
}
adrnasabah createElmnasabah(nasabah data){
/* membuat elemen baru yang berisi data nasabah, mengembalikan alamat
   elemen tersebut dengan next = nullptr */
    adrnasabah P= new Elmnasabah;
    P->info = data;
    P->next = nullptr;
    return P;
}
void insertFirstnasabah(Listnasabah &L, adrnasabah P){
/* I.S. list mungkin kosong, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada awal list */
    P->next = L.first;
    L.first = P;
}

void deleteFirstnasabah(Listnasabah &L, adrnasabah &P){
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

void deleteLastnasabah(Listnasabah &L, adrnasabah &P){
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong, P adalah alamat elemen terakhir sebelum
        dihapus, elemen terakhir list hilang dan list mungkin menjadi kosong,
        jika list kosong maka P = nullptr */
    P = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            deleteFirstnasabah(L, P);
        } else {
            adrnasabah Q = L.first;
            while (Q->next->next != nullptr) {
                Q = Q->next;
            }
            deleteAfternasabah(Q, P);
        }
    }
}

void deleteAfternasabah(adrnasabah Prec, adrnasabah &P){
/* I.S. list tidak kosong, Prec alamat salah satu elemen list dan
        Prec->next tidak nullptr
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list */
    P = Prec->next;
    Prec->next = P->next;
    P->next = nullptr;
}
void deleteByIdnasabah(Listnasabah &L, string id, adrnasabah &P){
/* I.S. list mungkin kosong
   F.S. jika ada elemen dengan info id = id, maka elemen dihapus dari list
        dan alamatnya disimpan di P, jika tidak ada maka P = nullptr */
    P = nullptr;
    if (L.first != nullptr) {
        if (L.first->info.id == id) {
            deleteFirstnasabah(L, P);
        } else {
            adrnasabah Q = L.first;
            while (Q->next != nullptr && Q->next->info.id != id) {
                Q = Q->next;
            }
            if (Q->next != nullptr) {
                deleteAfternasabah(Q, P);
            }
        }
    }
}

void printnasabah(Listnasabah L){
/* I.S. list mungkin kosong
   F.S. jika list tidak kosong menampilkan semua info yang ada pada list */
    adrnasabah Q = L.first;
    if (Q == nullptr) {
        cout << "(Belum ada data nasabah)" << endl;
    }
    while (Q != nullptr) {
        cout << "[" << Q->info.id << "] " << Q->info.nama
             << " | " << Q->info.kota << " | " << Q->info.telp << endl;
        Q = Q->next;
    }
}
int countnasabah(Listnasabah L){
/* mengembalikan jumlah elemen pada list */
    int n = 0;
    adrnasabah Q = L.first;
    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }
    return n;
}
