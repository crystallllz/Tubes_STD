#include <iostream>
#include <string>
#include "nasabah.h"
#include "produk.h"
#include "relasi.h"
#include "bst.h"
using namespace std;

/********* fitur laporan *********/


void tampilProduknasabah(ListRelasi LR, adrnasabah n) {
/* I.S. n terdefinisi, LR mungkin kosong
   F.S. menampilkan semua produk yang dimiliki nasabah n beserta tanggal,
        saldo, dan status, jika tidak ada maka ditampilkan pesan bahwa
        nasabah belum memiliki produk */
    int jml = 0;
    adrRelasi Q = LR.first;
    while (Q != nullptr) {
        if (Q->info.nasabah == n) {
            cout << "- " << Q->info.produk->info.nama << " (" << Q->info.produk->info.jenis
                 << ") | " << Q->info.tanggal << " | Rp" << Q->info.saldo
                 << " | " << Q->info.status << endl;
            jml++;
        }
        Q = Q->next;
    }
    if (jml == 0) {
        cout << "(Nasabah belum memiliki produk)" << endl;
    }
}


void tampilnasabahProduk(ListRelasi LR, adrProduk P) {
/* I.S. P terdefinisi, LR mungkin kosong
   F.S. menampilkan semua nasabah yang memiliki produk P, jika tidak ada
        maka ditampilkan pesan bahwa produk belum dimiliki nasabah */
    int jml = 0;
    adrRelasi Q = LR.first;
    while (Q != nullptr) {
        if (Q->info.produk == P) {
            cout << "- " << Q->info.nasabah->info.nama << " (" << Q->info.nasabah->info.id
                 << ") | " << Q->info.tanggal << " | Rp" << Q->info.saldo
                 << " | " << Q->info.status << endl;
            jml++;
        }
        Q = Q->next;
    }
    if (jml == 0) {
        cout << "(Produk belum dimiliki nasabah mana pun)" << endl;
    }
}

void tampilnasabahTanpaProduk(Listnasabah Ln, ListRelasi LR) {
/* I.S. Ln dan LR mungkin kosong
   F.S. menampilkan semua nasabah yang tidak memiliki relasi dengan produk
        mana pun */
    int jml = 0;
    adrnasabah Q = Ln.first;
    while (Q != nullptr) {
        if (countRelasinasabah(LR, Q) == 0) {
            cout << "- [" << Q->info.id << "] " << Q->info.nama << endl;
            jml++;
        }
        Q = Q->next;
    }
    if (jml == 0) {
        cout << "(Semua nasabah sudah memiliki produk)" << endl;
    }
}


void tampilProdukTanpanasabah(ListProduk LP, ListRelasi LR) {
/* I.S. LP dan LR mungkin kosong
   F.S. menampilkan semua produk yang tidak dimiliki oleh nasabah mana pun */
    int jml = 0;
    adrProduk Q = LP.first;
    while (Q != nullptr) {
        if (countRelasiProduk(LR, Q) == 0) {
            cout << "- [" << Q->info.kode << "] " << Q->info.nama << endl;
            jml++;
        }
        Q = Q->next;
    }
    if (jml == 0) {
        cout << "(Semua produk sudah memiliki nasabah)" << endl;
    }
}

/********* input dan menu *********/

/* menampilkan label, kemudian mengembalikan satu kata (tanpa spasi)
   yang diketik pengguna */
string bacaTeks(string label) {
    string s;
    cout << label;
    cin >> s;
    return s;
}

/* menampilkan label, kemudian mengembalikan angka bulat yang
   diketik pengguna */
int bacaAngka(string label) {
    int x;
    cout << label;
    cin >> x;
    return x;
}


void tampilMenu(int &pilihan) {
/* I.S. pilihan sembarang
   F.S. menu ditampilkan per kelompok fitur (nasabah, produk, relasi, laporan)
        dan pilihan berisi angka yang diketik pengguna */
    cout << endl << "===== BANK CUSTOMER & FINANCIAL PRODUCT SYSTEM =====" << endl;
    cout << "--- NASABAH ---" << endl;
    cout << " 1. Tambah nasabah" << endl;
    cout << " 2. Hapus nasabah (beserta relasinya)" << endl;
    cout << " 3. Cari nasabah" << endl;
    cout << " 4. Tampil nasabah (list)" << endl;
    cout << " 5. Tampil nasabah terurut ID (BST in-order)" << endl;
    cout << " 6. Edit data nasabah" << endl;
    cout << "--- PRODUK ---" << endl;
    cout << " 7. Tambah produk" << endl;
    cout << " 8. Hapus produk (beserta relasinya)" << endl;
    cout << " 9. Cari produk" << endl;
    cout << "10. Tampil produk (list)" << endl;
    cout << "11. Tampil produk terurut kode (BST in-order)" << endl;
    cout << "12. Edit data produk" << endl;
    cout << "--- RELASI ---" << endl;
    cout << "13. Nasabah mengambil produk" << endl;
    cout << "14. Nasabah menutup produk" << endl;
    cout << "15. Update relasi (saldo dan status)" << endl;
    cout << "16. Tampil semua relasi" << endl;
    cout << "--- LAPORAN ---" << endl;
    cout << "17. Tampil produk milik nasabah" << endl;
    cout << "18. Tampil nasabah pemilik produk" << endl;
    cout << "19. Nasabah tanpa produk" << endl;
    cout << "20. Produk tanpa nasabah" << endl;
    cout << " 0. Keluar" << endl;
    pilihan = bacaAngka("Pilihan : ");
    cout << endl;
}

/********* data awal *********/

void isiDataAwal(Listnasabah &Ln, ListProduk &LP, ListRelasi &LR, adrnode &rootN, adrnodeProduk &rootP) {
/* I.S. Ln, LP, LR, rootN, dan rootP kosong
   F.S. Ln, LP, LR, rootN, dan rootP terisi data awal (4 nasabah, 4 produk,
        dan 5 relasi) sebagai contoh data */
    string idn[4] = {"n002", "n001", "n004", "n003"};
    string naman[4] = {"Siti_Aminah", "Budi_Santoso", "Agus_Pratama", "Rina_Wijaya"};
    string kotan[4] = {"Jakarta", "Bandung", "Cimahi", "Bogor"};
    string telpn[4] = {"081200000002", "081200000001", "081200000004", "081200000003"};
    string kodeP[4] = {"P03", "P01", "P04", "P02"};
    string namaP[4] = {"Kredit_Rumah", "Tabungan_Prioritas", "Asuransi_Jiwa", "Deposito_Berjangka"};
    string jenisP[4] = {"Kredit", "Tabungan", "Asuransi", "Deposito"};
    int bungaP[4] = {8, 2, 0, 5};
    string rn[5] = {"n001", "n001", "n002", "n004", "n004"};
    string rP[5] = {"P01", "P02", "P01", "P01", "P03"};
    int rS[5] = {5000000, 20000000, 1500000, 750000, 300000000};
    int i;
    for (i = 0; i < 4; i++) {
        nasabah n;
        n.id = idn[i];
        n.nama = naman[i];
        n.kota = kotan[i];
        n.telp = telpn[i];
        adrnasabah A = createElmnasabah(n);
        insertFirstnasabah(Ln, A);
        insertBST(rootN, A);

        Produk p;
        p.kode = kodeP[i];
        p.nama = namaP[i];
        p.jenis = jenisP[i];
        p.bunga = bungaP[i];
        adrProduk B = createElmProduk(p);
        insertLastProduk(LP, B);
        insertBSTproduk(rootP, B);
    }
    for (i = 0; i < 5; i++) {
        Relasi r;
        r.nasabah = searchBST(rootN, rn[i]);
        r.produk = searchBSTproduk(rootP, rP[i]);
        r.tanggal = "01-01-2026";
        r.saldo = rS[i];
        r.status = "Aktif";
        insertFirstRelasi(LR, createElmRelasi(r));
    }
}

/********* fitur nasabah *********/


void tambahnasabah(Listnasabah &Ln, adrnode &rootN) {
/* I.S. Ln dan rootN bisa saja kosong
   F.S. jika id belum ada di tree maka nasabah baru ditempatkan pada awal Ln
        dan dimasukkan ke tree, jika id sudah ada maka Ln dan rootN tidak
        berubah */
    nasabah d;
    d.id = bacaTeks("ID nasabah : ");
    if (searchBST(rootN, d.id) != nullptr) {
        cout << "ID sudah dipakai!" << endl;
    } else {
        d.nama = bacaTeks("Nama       : ");
        d.kota = bacaTeks("Kota       : ");
        d.telp = bacaTeks("No. telp   : ");
        adrnasabah P = createElmnasabah(d);
        insertFirstnasabah(Ln, P);
        insertBST(rootN, P);
        cout << "Nasabah ditambahkan." << endl;
    }
}


void hapusnasabah(Listnasabah &Ln, ListRelasi &LR, adrnode &rootN) {
/* I.S. Ln, LR, dan rootN bisa saja kosong
   F.S. jika id ditemukan lewat tree maka nasabah dihapus dari tree, semua
        relasinya dihapus dari LR, kemudian nasabah dihapus dari Ln dan
        di-dealokasi */
    string id = bacaTeks("ID nasabah yang dihapus : ");
    adrnasabah P = searchBST(rootN, id);
    if (P == nullptr) {
        cout << "Nasabah tidak ditemukan." << endl;
    } else {
        deleteBST(rootN, id);
        deleteRelasiBynasabah(LR, P);
        deleteByIdnasabah(Ln, id, P);
        delete P;
        cout << "Nasabah beserta relasinya dihapus." << endl;
    }
}


void carinasabah(adrnode rootN) {
/* I.S. rootN bisa saja kosong
   F.S. jika id ditemukan maka data nasabah ditampilkan, jika tidak
        ditemukan maka ditampilkan pesan */
    string id = bacaTeks("ID nasabah dicari : ");
    adrnasabah P = searchBST(rootN, id);
    if (P == nullptr) {
        cout << "Nasabah tidak ditemukan." << endl;
    } else {
        cout << "Ditemukan: " << P->info.nama << " | " << P->info.kota
             << " | " << P->info.telp << endl;
    }
}


void editnasabah(adrnode rootN) {
/* I.S. rootN bisa saja kosong
   F.S. jika id ditemukan lewat tree maka nama, kota, dan no. telp nasabah
        diganti dengan input baru (id tidak berubah), jika tidak ditemukan
        maka ditampilkan pesan */
    string id = bacaTeks("ID nasabah yang diedit : ");
    adrnasabah P = searchBST(rootN, id);
    if (P == nullptr) {
        cout << "Nasabah tidak ditemukan." << endl;
    } else {
        cout << "Data saat ini: " << P->info.nama << " | " << P->info.kota
             << " | " << P->info.telp << endl;
        P->info.nama = bacaTeks("Nama baru     : ");
        P->info.kota = bacaTeks("Kota baru     : ");
        P->info.telp = bacaTeks("No. telp baru : ");
        cout << "Data nasabah diubah." << endl;
    }
}

/********* fitur produk *********/


void tambahProduk(ListProduk &LP, adrnodeProduk &rootP) {
/* I.S. LP dan rootP bisa saja kosong
   F.S. jika kode belum ada di tree maka produk baru ditempatkan pada akhir
        LP dan dimasukkan ke tree, jika kode sudah ada maka LP dan rootP
        tidak berubah */
    Produk d;
    d.kode = bacaTeks("Kode produk  : ");
    if (searchBSTproduk(rootP, d.kode) != nullptr) {
        cout << "Kode sudah dipakai!" << endl;
    } else {
        d.nama = bacaTeks("Nama produk  : ");
        d.jenis = bacaTeks("Jenis        : ");
        d.bunga = bacaAngka("Bunga (%)    : ");
        adrProduk P = createElmProduk(d);
        insertLastProduk(LP, P);
        insertBSTproduk(rootP, P);
        cout << "Produk ditambahkan." << endl;
    }
}


void hapusProduk(ListProduk &LP, ListRelasi &LR, adrnodeProduk &rootP) {
/* I.S. LP, LR, dan rootP bisa saja kosong
   F.S. jika kode ditemukan lewat tree maka produk dihapus dari tree, semua
        relasinya dihapus dari LR, kemudian produk dihapus dari LP dan
        di-dealokasi */
    string kode = bacaTeks("Kode produk yang dihapus : ");
    adrProduk P = searchBSTproduk(rootP, kode);
    if (P == nullptr) {
        cout << "Produk tidak ditemukan." << endl;
    } else {
        deleteBSTproduk(rootP, kode);
        deleteRelasiByProduk(LR, P);
        deleteByKodeProduk(LP, kode, P);
        delete P;
        cout << "Produk beserta relasinya dihapus." << endl;
    }
}


void cariProduk(adrnodeProduk rootP) {
/* I.S. rootP bisa saja kosong
   F.S. jika kode ditemukan maka data produk ditampilkan, jika tidak
        ditemukan maka ditampilkan pesan */
    string kode = bacaTeks("Kode produk dicari : ");
    adrProduk P = searchBSTproduk(rootP, kode);
    if (P == nullptr) {
        cout << "Produk tidak ditemukan." << endl;
    } else {
        cout << "Ditemukan: " << P->info.nama << " | " << P->info.jenis
             << " | bunga " << P->info.bunga << "%" << endl;
    }
}


void editProduk(adrnodeProduk rootP) {
/* I.S. rootP bisa saja kosong
   F.S. jika kode ditemukan lewat tree maka nama, jenis, dan bunga produk
        diganti dengan input baru (kode tidak berubah), jika tidak
        ditemukan maka ditampilkan pesan */
    string kode = bacaTeks("Kode produk yang diedit : ");
    adrProduk P = searchBSTproduk(rootP, kode);
    if (P == nullptr) {
        cout << "Produk tidak ditemukan." << endl;
    } else {
        cout << "Data saat ini: " << P->info.nama << " | " << P->info.jenis
             << " | bunga " << P->info.bunga << "%" << endl;
        P->info.nama = bacaTeks("Nama baru  : ");
        P->info.jenis = bacaTeks("Jenis baru : ");
        P->info.bunga = bacaAngka("Bunga baru (%) : ");
        cout << "Data produk diubah." << endl;
    }
}

/********* fitur relasi *********/


void ambilProduk(ListRelasi &LR, adrnode rootN, adrnodeProduk rootP) {
/* I.S. LR, rootN, dan rootP bisa saja kosong
   F.S. jika nasabah dan produk ditemukan lewat tree serta belum berelasi
        maka relasi baru ditempatkan pada awal LR */
    adrnasabah n = searchBST(rootN, bacaTeks("ID nasabah  : "));
    adrProduk P = searchBSTproduk(rootP, bacaTeks("Kode produk : "));
    if (n == nullptr || P == nullptr) {
        cout << "Nasabah atau produk tidak ditemukan." << endl;
    } else if (findRelasi(LR, n, P) != nullptr) {
        cout << "Nasabah sudah memiliki produk ini." << endl;
    } else {
        Relasi r;
        r.nasabah = n;
        r.produk = P;
        r.tanggal = bacaTeks("Tanggal buka (dd-mm-yyyy) : ");
        r.saldo = bacaAngka("Saldo / nominal : ");
        r.status = "Aktif";
        insertFirstRelasi(LR, createElmRelasi(r));
        cout << "Relasi berhasil dibuat." << endl;
    }
}


void tutupProduk(ListRelasi &LR, adrnode rootN, adrnodeProduk rootP) {
/* I.S. LR, rootN, dan rootP bisa saja kosong
   F.S. jika relasi antara nasabah dan produk ada maka relasi dihapus dari
        LR, jika tidak ada maka LR tidak berubah */
    adrnasabah n = searchBST(rootN, bacaTeks("ID nasabah  : "));
    adrProduk P = searchBSTproduk(rootP, bacaTeks("Kode produk : "));
    bool ok = false;
    if (n != nullptr && P != nullptr) {
        deleteRelasi(LR, n, P, ok);
    }
    if (ok) {
        cout << "Produk berhasil ditutup." << endl;
    } else {
        cout << "Relasi tidak ditemukan." << endl;
    }
}


void updateRelasi(ListRelasi LR, adrnode rootN, adrnodeProduk rootP) {
/* I.S. LR, rootN, dan rootP bisa saja kosong
   F.S. jika relasi antara nasabah dan produk ada maka saldo dan status
        relasi diganti dengan input baru, jika tidak ada maka LR tidak
        berubah */
    adrnasabah n = searchBST(rootN, bacaTeks("ID nasabah  : "));
    adrProduk P = searchBSTproduk(rootP, bacaTeks("Kode produk : "));
    adrRelasi R = nullptr;
    if (n != nullptr && P != nullptr) {
        R = findRelasi(LR, n, P);
    }
    if (R == nullptr) {
        cout << "Relasi tidak ditemukan." << endl;
    } else {
        cout << "Saldo saat ini : " << R->info.saldo << " | status " << R->info.status << endl;
        R->info.saldo = bacaAngka("Saldo baru : ");
        int s = bacaAngka("Status (1 = Aktif, 2 = Nonaktif) : ");
        if (s == 1) {
            R->info.status = "Aktif";
            cout << "Relasi diperbarui." << endl;
        } else if (s == 2) {
            R->info.status = "Nonaktif";
            cout << "Relasi diperbarui." << endl;
        } else {
            cout << "Pilihan status tidak valid, status tidak diubah." << endl;
        }
    }
}

/********* menu laporan *********/

void menuProduknasabah(ListRelasi LR, adrnode rootN) {
/* I.S. LR dan rootN bisa saja kosong
   F.S. jika nasabah ditemukan maka semua produk milik nasabah ditampilkan */
    adrnasabah n = searchBST(rootN, bacaTeks("ID nasabah : "));
    if (n == nullptr) {
        cout << "Nasabah tidak ditemukan." << endl;
    } else {
        cout << "Produk milik " << n->info.nama << ":" << endl;
        tampilProduknasabah(LR, n);
    }
}


void menunasabahProduk(ListRelasi LR, adrnodeProduk rootP) {
/* I.S. LR dan rootP bisa saja kosong
   F.S. jika produk ditemukan maka semua nasabah pemilik produk ditampilkan */
    adrProduk P = searchBSTproduk(rootP, bacaTeks("Kode produk : "));
    if (P == nullptr) {
        cout << "Produk tidak ditemukan." << endl;
    } else {
        cout << "Pemilik " << P->info.nama << ":" << endl;
        tampilnasabahProduk(LR, P);
    }
}

int main() {
    Listnasabah Ln;
    ListProduk LP;
    ListRelasi LR;
    adrnode rootN;
    adrnodeProduk rootP;
    int pilihan;

    createListnasabah(Ln);
    createListProduk(LP);
    createListRelasi(LR);
    createBST(rootN);
    createBSTproduk(rootP);
    isiDataAwal(Ln, LP, LR, rootN, rootP);

    tampilMenu(pilihan);
    while (pilihan != 0) {
        if (pilihan == 1) {
            tambahnasabah(Ln, rootN);
        } else if (pilihan == 2) {
            hapusnasabah(Ln, LR, rootN);
        } else if (pilihan == 3) {
            carinasabah(rootN);
        } else if (pilihan == 4) {
            printnasabah(Ln);
        } else if (pilihan == 5) {
            inOrderBST(rootN);
        } else if (pilihan == 6) {
            editnasabah(rootN);
        } else if (pilihan == 7) {
            tambahProduk(LP, rootP);
        } else if (pilihan == 8) {
            hapusProduk(LP, LR, rootP);
        } else if (pilihan == 9) {
            cariProduk(rootP);
        } else if (pilihan == 10) {
            printProduk(LP);
        } else if (pilihan == 11) {
            inOrderBSTproduk(rootP);
        } else if (pilihan == 12) {
            editProduk(rootP);
        } else if (pilihan == 13) {
            ambilProduk(LR, rootN, rootP);
        } else if (pilihan == 14) {
            tutupProduk(LR, rootN, rootP);
        } else if (pilihan == 15) {
            updateRelasi(LR, rootN, rootP);
        } else if (pilihan == 16) {
            printRelasi(LR);
        } else if (pilihan == 17) {
            menuProduknasabah(LR, rootN);
        } else if (pilihan == 18) {
            menunasabahProduk(LR, rootP);
        } else if (pilihan == 19) {
            tampilnasabahTanpaProduk(Ln, LR);
        } else if (pilihan == 20) {
            tampilProdukTanpanasabah(LP, LR);
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
        tampilMenu(pilihan);
    }

    cout << "Terima kasih." << endl;
    return 0;
}
