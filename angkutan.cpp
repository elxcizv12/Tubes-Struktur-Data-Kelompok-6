#include "transportasi.h"

void createListAngkutan(ListAngkutan &L) {
    L.first = NULL;
}

adrAngkutan createElmAngkutan(Angkutan x) {
    adrAngkutan P = new elmAngkutan;
    P->info = x;
    P->next = NULL;
    return P;
}

void insertFirstAngkutan(ListAngkutan &L, adrAngkutan P) {
    P->next = L.first;
    L.first = P;
}

adrAngkutan findAngkutan(ListAngkutan L, string kode) {
    adrAngkutan P = L.first;
    while (P != NULL) {
        if (P->info.kodeAngkutan == kode) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showAngkutan(ListAngkutan L) {
    adrAngkutan P = L.first;
    if (P == NULL) {
        cout << "Data angkutan kosong." << endl;
    }
    while (P != NULL) {
        cout << P->info.kodeAngkutan << " - " << P->info.namaAngkutan << endl;
        P = P->next;
    }
}

bool hapusAngkutan(ListAngkutan &LA, ListRelasi &LR, string kode) {
    adrAngkutan P = findAngkutan(LA, kode);
    if (P == NULL) {
        return false;
    }

    // Hapus relasi yang menunjuk ke P sebelum menghapus P.
    hapusRelasiParent(LR, P);
    if (P == LA.first) {
        LA.first = P->next;
    } else {
        adrAngkutan Q = LA.first;
        while (Q->next != P) {
            Q = Q->next;
        }
        Q->next = P->next;
    }
    delete P;
    return true;
}

void showDaerahDariAngkutan(adrAngkutan P, ListRelasi LR) {
    if (P == NULL) {
        cout << "Angkutan tidak ditemukan." << endl;
        return;
    }
    adrRelasi R = LR.first;
    int jumlah = 0;
    while (R != NULL) {
        if (R->parent == P) {
            cout << "  - " << R->child->info.kodeDaerah << " | "
                 << R->child->info.namaDaerah << endl;
            jumlah++;
        }
        R = R->next;
    }
    if (jumlah == 0) {
        cout << "  Belum ada daerah yang terhubung." << endl;
    }
    cout << "  Total daerah: " << jumlah << endl;
}

void showSemuaData(ListAngkutan LA, ListRelasi LR) {
    adrAngkutan P = LA.first;
    if (P == NULL) {
        cout << "Data angkutan kosong." << endl;
    }
    while (P != NULL) {
        cout << "\n" << P->info.kodeAngkutan << " - "
             << P->info.namaAngkutan << endl;
        showDaerahDariAngkutan(P, LR);
        P = P->next;
    }
}
