#include "transportasi.h"

void createListDaerah(ListDaerah &L) {
    L.first = NULL;
    L.last = NULL;
}

adrDaerah createElmDaerah(Daerah x) {
    adrDaerah P = new elmDaerah;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertLastDaerah(ListDaerah &L, adrDaerah P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

adrDaerah findDaerah(ListDaerah L, string kode) {
    adrDaerah P = L.first;
    while (P != NULL) {
        if (P->info.kodeDaerah == kode) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showDaerah(ListDaerah L) {
    adrDaerah P = L.first;
    if (P == NULL) {
        cout << "Data daerah kosong." << endl;
    }
    while (P != NULL) {
        cout << P->info.kodeDaerah << " - " << P->info.namaDaerah << endl;
        P = P->next;
    }
}

bool hapusDaerah(ListDaerah &LD, ListRelasi &LR, string kode) {
    adrDaerah P = findDaerah(LD, kode);
    if (P == NULL) {
        return false;
    }

    hapusRelasiChild(LR, P);
    // Sambungkan kembali tetangga P, termasuk first dan last.
    if (P->prev == NULL) {
        LD.first = P->next;
    } else {
        P->prev->next = P->next;
    }
    if (P->next == NULL) {
        LD.last = P->prev;
    } else {
        P->next->prev = P->prev;
    }
    delete P;
    return true;
}

void showAngkutanDariDaerah(adrDaerah P, ListRelasi LR) {
    if (P == NULL) {
        cout << "Daerah tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = LR.first;
    int jumlah = 0;
    while (R != NULL) {
        if (R->child == P) {
            cout << "  - " << R->parent->info.kodeAngkutan << " | "
                 << R->parent->info.namaAngkutan << endl;
            jumlah++;
        }
        R = R->next;
    }
    if (jumlah == 0) {
        cout << "  Belum ada angkutan yang terhubung." << endl;
    }
    cout << "  Total angkutan: " << jumlah << endl;
}

int hitungAngkutan(adrDaerah P, ListRelasi LR) {
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == P) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

void analisisTransportasi(ListDaerah LD, ListRelasi LR) {
    if (LD.first == NULL) {
        cout << "Data daerah kosong." << endl;
        return;
    }
    int minimum = hitungAngkutan(LD.first, LR);
    int maksimum = minimum;
    adrDaerah P = LD.first;
    cout << "Jumlah pilihan angkutan per daerah:" << endl;
    while (P != NULL) {
        int jumlah = hitungAngkutan(P, LR);
        cout << "  " << P->info.kodeDaerah << " - " << P->info.namaDaerah
             << ": " << jumlah << endl;
        if (jumlah < minimum) minimum = jumlah;
        if (jumlah > maksimum) maksimum = jumlah;
        P = P->next;
    }
    cout << "\nDaerah paling mudah dijangkau (" << maksimum << " angkutan):" << endl;
    P = LD.first;
    while (P != NULL) {
        if (hitungAngkutan(P, LR) == maksimum) {
            cout << "  - " << P->info.kodeDaerah << " | " << P->info.namaDaerah << endl;
        }
        P = P->next;
    }
    cout << "\nDaerah paling sulit dijangkau (" << minimum << " angkutan):" << endl;
    P = LD.first;
    while (P != NULL) {
        if (hitungAngkutan(P, LR) == minimum) {
            cout << "  - " << P->info.kodeDaerah << " | " << P->info.namaDaerah << endl;
        }
        P = P->next;
    }
    if (minimum == maksimum) {
        cout << "Semua daerah memiliki jumlah pilihan angkutan yang sama." << endl;
    }
}
