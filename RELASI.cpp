#include "RELASI.h"

void createListRelasi(ListRelasi &L) {
    L.first = nullptr;
}

adrRelasi createElmRelasi(Relasi data) {
    adrRelasi P = new ElmRelasi;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi P) {
    P->next = L.first;
    L.first = P;
}

adrRelasi findRelasi(ListRelasi L, adrnasabah n, adrProduk P) {
    adrRelasi Q = L.first;

    while (Q != nullptr && (Q->info.nasabah != n || Q->info.produk != P)) {
        Q = Q->next;
    }

    return Q;
}

void deleteRelasi(ListRelasi &L, adrnasabah n, adrProduk P, bool &berhasil) {
    berhasil = false;

    if (L.first != nullptr) {
        adrRelasi Q = findRelasi(L, n, P);

        if (Q != nullptr) {
            if (Q == L.first) {
                L.first = Q->next;
            } else {
                adrRelasi Prec = L.first;

                while (Prec->next != Q) {
                    Prec = Prec->next;
                }

                Prec->next = Q->next;
            }

            Q->next = nullptr;
            delete Q;
            berhasil = true;
        }
    }
}

void deleteRelasiBynasabah(ListRelasi &L, adrnasabah n) {
    adrRelasi P = L.first;
    adrRelasi Prec = nullptr;

    while (P != nullptr) {
        if (P->info.nasabah == n) {
            adrRelasi Hapus = P;
            P = P->next;

            if (Prec == nullptr) {
                L.first = P;
            } else {
                Prec->next = P;
            }

            delete Hapus;
        } else {
            Prec = P;
            P = P->next;
        }
    }
}

void deleteRelasiByProduk(ListRelasi &L, adrProduk P) {
    adrRelasi Q = L.first;
    adrRelasi Prec = nullptr;

    while (Q != nullptr) {
        if (Q->info.produk == P) {
            adrRelasi Hapus = Q;
            Q = Q->next;

            if (Prec == nullptr) {
                L.first = Q;
            } else {
                Prec->next = Q;
            }

            delete Hapus;
        } else {
            Prec = Q;
            Q = Q->next;
        }
    }
}

int countRelasi(ListRelasi L) {
    int n = 0;
    adrRelasi Q = L.first;

    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }

    return n;
}

int countRelasinasabah(ListRelasi L, adrnasabah n) {
    int jumlah = 0;
    adrRelasi Q = L.first;

    while (Q != nullptr) {
        if (Q->info.nasabah == n) {
            jumlah++;
        }

        Q = Q->next;
    }

    return jumlah;
}

int countRelasiProduk(ListRelasi L, adrProduk P) {
    int jumlah = 0;
    adrRelasi Q = L.first;

    while (Q != nullptr) {
        if (Q->info.produk == P) {
            jumlah++;
        }

        Q = Q->next;
    }

    return jumlah;
}

int totalSaldonasabah(ListRelasi L, adrnasabah n) {
    int total = 0;
    adrRelasi Q = L.first;

    while (Q != nullptr) {
        if (Q->info.nasabah == n) {
            total = total + Q->info.saldo;
        }

        Q = Q->next;
    }

    return total;
}

void printRelasi(ListRelasi L) {
    adrRelasi Q = L.first;

    if (Q == nullptr) {
        cout << "(Belum ada data relasi)" << endl;
    }

    while (Q != nullptr) {
        cout << "Nasabah : " << Q->info.nasabah->info.nama << endl;
        cout << "Produk  : " << Q->info.produk->info.nama << endl;
        cout << "Tanggal : " << Q->info.tanggal << endl;
        cout << "Saldo   : " << Q->info.saldo << endl;
        cout << "Status  : " << Q->info.status << endl;
        cout << "--------------------------" << endl;

        Q = Q->next;
    }
}
